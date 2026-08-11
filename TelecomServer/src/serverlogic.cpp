#include "serverlogic.h"

#include <QJsonDocument>
#include <QJsonObject>
#include <QDateTime>
#include <QUuid>

ServerLogic::ServerLogic(QObject *parent)
    : QObject(parent),
    server_(new QTcpServer(this)),
    next_client_id_(1) {
}

ServerLogic::~ServerLogic() {
    StopServer();
}

void ServerLogic::StartServer(quint16 port) {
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
    // Отключаем всех клиентов.
    for (auto it = clients_.begin(); it != clients_.end(); ++it) {
        it.value()->disconnectFromHost();
        it.value()->deleteLater();
    }
    clients_.clear();

    server_->close();
    emit LogMessage("Сервер остановлен.");
}

void ServerLogic::SendStartToAll() {
    QJsonObject command;
    command["type"] = "StartCommand";

    for (auto it = clients_.begin(); it != clients_.end(); ++it) {
        SendJsonToClient(it.value(), command);
    }

    emit LogMessage("Команда старта отправлена всем клиентам.");
}

void ServerLogic::SendStopToAll() {
    QJsonObject command;
    command["type"] = "StopCommand";

    for (auto it = clients_.begin(); it != clients_.end(); ++it) {
        SendJsonToClient(it.value(), command);
    }

    emit LogMessage("Команда остановки отправлена всем клиентам.");
}

void ServerLogic::SendConfigurationToAll(const QJsonObject &config) {
    for (auto it = clients_.begin(); it != clients_.end(); ++it) {
        SendJsonToClient(it.value(), config);
    }

    emit LogMessage("Конфигурация отправлена всем клиентам.");
}

// --- Приватные методы ---

void ServerLogic::OnNewConnection() {
    while (server_->hasPendingConnections()) {
        QTcpSocket *socket = server_->nextPendingConnection();
        QString client_id = GenerateClientId();
        QString ip = socket->peerAddress().toString();
        int port = socket->peerPort();

        clients_.insert(client_id, socket);

        connect(socket, &QTcpSocket::readyRead,
                this, &ServerLogic::OnReadyRead);
        connect(socket, &QTcpSocket::disconnected,
                this, &ServerLogic::OnClientDisconnected);

        // Отправляем подтверждение подключения.
        QJsonObject ack;
        ack["type"] = "ConnectionAck";
        ack["status"] = "ok";
        ack["client_id"] = client_id;
        SendJsonToClient(socket, ack);

        emit ClientConnected(client_id, ip, port);
        emit LogMessage(QString("Клиент %1 подключился (%2:%3).")
                            .arg(client_id, ip, QString::number(port)));
    }
}

void ServerLogic::OnReadyRead() {
    QTcpSocket *socket = qobject_cast<QTcpSocket*>(sender());
    if (!socket) return;

    // Находим ID клиента по сокету.
    QString client_id;
    for (auto it = clients_.begin(); it != clients_.end(); ++it) {
        if (it.value() == socket) {
            client_id = it.key();
            break;
        }
    }
    if (client_id.isEmpty()) return;

    // Читаем все данные из сокета.
    QByteArray data = socket->readAll();

    // Пакеты разделены символом '\n'.
    // Обрабатываем каждый JSON отдельно.
    QList<QByteArray> packets = data.split('\n');
    for (const QByteArray &packet : packets) {
        if (packet.trimmed().isEmpty()) continue;

        QJsonParseError parse_error;
        QJsonDocument doc = QJsonDocument::fromJson(packet, &parse_error);

        if (parse_error.error != QJsonParseError::NoError) {
            emit LogMessage(QString("Ошибка парсинга JSON от клиента %1: %2")
                                .arg(client_id, parse_error.errorString()));
            continue;
        }

        if (!doc.isObject()) {
            emit LogMessage(QString("Получен не JSON-объект от клиента %1.")
                                .arg(client_id));
            continue;
        }

        QJsonObject json = doc.object();
        QString type = json["type"].toString();

        if (type.isEmpty()) {
            emit LogMessage(QString("JSON без типа от клиента %1.")
                                .arg(client_id));
            continue;
        }

        // Парсим содержимое для отображения.
        QString parsed = ParseDataContent(json, type);
        QDateTime now = QDateTime::currentDateTime();

        emit DataReceived(client_id, type, parsed, now);
    }
}

void ServerLogic::OnClientDisconnected() {
    QTcpSocket *socket = qobject_cast<QTcpSocket*>(sender());
    if (!socket) return;

    // Находим и удаляем клиента.
    QString client_id;
    for (auto it = clients_.begin(); it != clients_.end(); ++it) {
        if (it.value() == socket) {
            client_id = it.key();
            clients_.erase(it);
            break;
        }
    }

    if (!client_id.isEmpty()) {
        emit ClientDisconnected(client_id);
        emit LogMessage(QString("Клиент %1 отключился.").arg(client_id));
    }

    socket->deleteLater();
}

QString ServerLogic::GenerateClientId() {
    return QString::number(next_client_id_++);
}

void ServerLogic::SendJsonToClient(QTcpSocket *socket,
                                   const QJsonObject &json) {
    QJsonDocument doc(json);
    QByteArray data = doc.toJson(QJsonDocument::Compact) + "\n";
    socket->write(data);
    socket->flush();
}

QString ServerLogic::ParseDataContent(const QJsonObject &json,
                                      const QString &type) {
    if (type == "NetworkMetrics") {
        double bandwidth = json["bandwidth"].toDouble();
        double latency = json["latency"].toDouble();
        double packet_loss = json["packet_loss"].toDouble();
        return QString("BW=%1 Mbps, Lat=%2 ms, Loss=%3%")
            .arg(bandwidth, 0, 'f', 1)
            .arg(latency, 0, 'f', 1)
            .arg(packet_loss * 100.0, 0, 'f', 2);

    } else if (type == "DeviceStatus") {
        int uptime = json["uptime"].toInt();
        int cpu = json["cpu_usage"].toInt();
        int mem = json["memory_usage"].toInt();
        return QString("Uptime=%1s, CPU=%2%, MEM=%3%")
            .arg(uptime)
            .arg(cpu)
            .arg(mem);

    } else if (type == "Log") {
        QString severity = json["severity"].toString();
        QString message = json["message"].toString();
        // Обрезаем сообщение для таблицы до 100 символов.
        QString short_msg = message.left(100);
        if (message.length() > 100) short_msg += "...";
        return QString("[%1] %2").arg(severity, short_msg);

    } else {
        // Неизвестный тип — выводим весь JSON компактно.
        QJsonDocument doc(json);
        QString compact = doc.toJson(QJsonDocument::Compact);
        return compact.left(100);
    }
}