#include "serverlogic.h"

#include <QJsonDocument>
#include <QJsonObject>
#include <QDateTime>

ServerLogic::ServerLogic(QObject *parent)
    : QObject(parent),
    server_(nullptr),
    next_client_id_(1) {
    // QTcpServer создаётся в Initialize() в контексте рабочего потока.
}

ServerLogic::~ServerLogic() {
    if (server_) {
        server_->deleteLater();
        server_ = nullptr;
    }
}

void ServerLogic::Initialize() {
    server_ = new QTcpServer(this);
}

void ServerLogic::StartServer(quint16 port) {
    if (!server_) {
        emit LogMessage("Ошибка: сервер не инициализирован.");
        return;
    }

    if (server_->isListening()) {
        emit LogMessage("Сервер уже запущен.");
        return;
    }

    connect(server_, &QTcpServer::newConnection,
            this, &ServerLogic::OnNewConnection);

    if (!server_->listen(QHostAddress::Any, port)) {
        emit LogMessage(QString("Ошибка запуска сервера: %1")
                            .arg(server_->errorString()));
        return;
    }

    emit LogMessage(QString("Сервер запущен на порту %1.").arg(port));
}

void ServerLogic::StopServer() {
    if (!server_) return;

    server_->close();

    // Собираем ID всех клиентов.
    const QList<QString> client_ids = clients_.keys();

    // Отключаем каждого клиента.
    // OnClientDisconnected удалит их из QMap и QHash.
    for (const QString &client_id : client_ids) {
        QTcpSocket *socket = clients_.value(client_id).socket;
        if (socket) {
            socket->disconnectFromHost();
        }
    }

    emit LogMessage("Сервер остановлен.");
}

void ServerLogic::SendStartToAll() {
    QJsonObject command;
    command["type"] = "StartCommand";

    for (auto it = clients_.begin(); it != clients_.end(); ++it) {
        SendJsonToClient(it.value().socket, command);
    }

    emit LogMessage("Команда старта отправлена всем клиентам.");
}

void ServerLogic::SendStopToAll() {
    QJsonObject command;
    command["type"] = "StopCommand";

    for (auto it = clients_.begin(); it != clients_.end(); ++it) {
        SendJsonToClient(it.value().socket, command);
    }

    emit LogMessage("Команда остановки отправлена всем клиентам.");
}

void ServerLogic::SendConfigurationToAll(const QJsonObject &config) {
    for (auto it = clients_.begin(); it != clients_.end(); ++it) {
        SendJsonToClient(it.value().socket, config);
    }

    emit LogMessage("Конфигурация отправлена всем клиентам.");
}

// --- Приватные слоты ---

void ServerLogic::OnNewConnection() {
    while (server_->hasPendingConnections()) {
        QTcpSocket *socket = server_->nextPendingConnection();

        // Перемещаем сокет в поток ServerLogic.
        socket->moveToThread(thread());

        ClientInfo client;
        client.id = GenerateClientId();
        client.ip_address = socket->peerAddress().toString();
        client.port = socket->peerPort();
        client.socket = socket;
        client.is_active = true;

        clients_.insert(client.id, client);
        socket_to_client_id_.insert(socket, client.id);

        connect(socket, &QTcpSocket::readyRead,
                this, &ServerLogic::OnReadyRead);
        connect(socket, &QTcpSocket::disconnected,
                this, &ServerLogic::OnClientDisconnected);

        // Подтверждение подключения.
        QJsonObject ack;
        ack["type"] = "ConnectionAck";
        ack["status"] = "ok";
        ack["client_id"] = client.id;
        SendJsonToClient(socket, ack);

        emit ClientConnected(client.id, client.ip_address, client.port);
        emit LogMessage(QString("Клиент %1 подключился (%2:%3).")
                            .arg(client.id, client.ip_address,
                                 QString::number(client.port)));
    }
}

void ServerLogic::OnReadyRead() {
    QTcpSocket *socket = qobject_cast<QTcpSocket*>(sender());
    if (!socket) return;

    const QString client_id = FindClientIdBySocket(socket);
    if (client_id.isEmpty()) return;

    // Накапливаем данные в буфере клиента.
    clients_[client_id].receive_buffer.append(socket->readAll());
    QByteArray &buffer = clients_[client_id].receive_buffer;

    // Разбираем все полные JSON-пакеты из буфера.
    while (true) {
        const int separator_index = buffer.indexOf('\n');
        if (separator_index == -1) break;

        const QByteArray packet = buffer.left(separator_index).trimmed();
        buffer.remove(0, separator_index + 1);

        if (!packet.isEmpty()) {
            ProcessJsonPacket(client_id, packet);
        }
    }
}

void ServerLogic::OnClientDisconnected() {
    QTcpSocket *socket = qobject_cast<QTcpSocket*>(sender());
    if (!socket) return;

    const QString client_id = FindClientIdBySocket(socket);
    if (client_id.isEmpty()) return;

    clients_.remove(client_id);
    socket_to_client_id_.remove(socket);

    emit ClientDisconnected(client_id);
    emit LogMessage(QString("Клиент %1 отключился.").arg(client_id));

    socket->deleteLater();
}

// --- Приватные методы ---

QString ServerLogic::GenerateClientId() {
    return QString::number(next_client_id_++);
}

QString ServerLogic::FindClientIdBySocket(QTcpSocket *socket) const {
    return socket_to_client_id_.value(socket);
}

void ServerLogic::SendJsonToClient(QTcpSocket *socket,
                                   const QJsonObject &json) {
    if (!socket) return;
    if (socket->state() != QAbstractSocket::ConnectedState) return;

    QJsonDocument doc(json);
    QByteArray data = doc.toJson(QJsonDocument::Compact) + "\n";
    socket->write(data);
}

void ServerLogic::ProcessJsonPacket(const QString &client_id,
                                    const QByteArray &packet) {
    QJsonParseError parse_error;
    QJsonDocument doc = QJsonDocument::fromJson(packet, &parse_error);

    if (parse_error.error != QJsonParseError::NoError) {
        emit LogMessage(QString("Ошибка парсинга JSON от клиента %1: %2")
                            .arg(client_id, parse_error.errorString()));
        return;
    }

    if (!doc.isObject()) {
        emit LogMessage(QString("Получен не JSON-объект от клиента %1.")
                            .arg(client_id));
        return;
    }

    QJsonObject json = doc.object();
    QString type = json["type"].toString();

    if (type.isEmpty()) {
        emit LogMessage(QString("JSON без поля type от клиента %1.")
                            .arg(client_id));
        return;
    }

    QString error_message;
    if (!ValidateJson(json, &error_message)) {
        emit LogMessage(QString("Некорректный %1 от клиента %2: %3")
                            .arg(type, client_id, error_message));
        return;
    }

    DataObject data;
    data.client_id = client_id;
    data.type = type;
    data.parsed_content = ParseDataContent(json, type);
    data.timestamp = QDateTime::currentDateTime();
    data.raw_json = json;

    emit DataReceived(data);
}

QString ServerLogic::ParseDataContent(const QJsonObject &json,
                                      const QString &type) {
    if (type == "NetworkMetrics") {
        const double bandwidth = json["bandwidth"].toDouble();
        const double latency = json["latency"].toDouble();
        const double packet_loss = json["packet_loss"].toDouble();
        return QString("BW=%1 Mbps, Lat=%2 ms, Loss=%3%")
            .arg(bandwidth, 0, 'f', 1)
            .arg(latency, 0, 'f', 1)
            .arg(packet_loss * 100.0, 0, 'f', 2);

    } else if (type == "DeviceStatus") {
        const int uptime = json["uptime"].toInt();
        const int cpu = json["cpu_usage"].toInt();
        const int mem = json["memory_usage"].toInt();
        return QString("Uptime=%1s, CPU=%2%, MEM=%3%")
            .arg(uptime)
            .arg(cpu)
            .arg(mem);

    } else if (type == "Log") {
        const QString severity = json["severity"].toString();
        const QString message = json["message"].toString();
        QString short_msg = message.left(100);
        if (message.length() > 100) short_msg += "...";
        return QString("[%1] %2").arg(severity, short_msg);

    } else {
        QJsonDocument doc(json);
        return doc.toJson(QJsonDocument::Compact).left(100);
    }
}

bool ServerLogic::ValidateJson(const QJsonObject &json,
                               QString *error_message) const {
    const QString type = json["type"].toString();

    if (type == "NetworkMetrics") {
        if (!json.contains("bandwidth") || !json["bandwidth"].isDouble()) {
            *error_message = "отсутствует или некорректно поле bandwidth";
            return false;
        }
        if (!json.contains("latency") || !json["latency"].isDouble()) {
            *error_message = "отсутствует или некорректно поле latency";
            return false;
        }
        if (!json.contains("packet_loss") || !json["packet_loss"].isDouble()) {
            *error_message = "отсутствует или некорректно поле packet_loss";
            return false;
        }
        return true;

    } else if (type == "DeviceStatus") {
        if (!json.contains("uptime") || !json["uptime"].isDouble()) {
            *error_message = "отсутствует или некорректно поле uptime";
            return false;
        }
        if (!json.contains("cpu_usage") || !json["cpu_usage"].isDouble()) {
            *error_message = "отсутствует или некорректно поле cpu_usage";
            return false;
        }
        if (!json.contains("memory_usage") || !json["memory_usage"].isDouble()) {
            *error_message = "отсутствует или некорректно поле memory_usage";
            return false;
        }
        return true;

    } else if (type == "Log") {
        if (!json.contains("message") || !json["message"].isString()) {
            *error_message = "отсутствует или некорректно поле message";
            return false;
        }
        if (!json.contains("severity") || !json["severity"].isString()) {
            *error_message = "отсутствует или некорректно поле severity";
            return false;
        }
        return true;
    }

    *error_message = "неизвестный тип данных";
    return false;
}