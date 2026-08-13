#include "deviceemulator.h"

#include <QJsonDocument>
#include <QJsonObject>
#include <QDebug>
#include <QRandomGenerator>

#ifdef Q_OS_WIN
#include <windows.h>
#endif

#include "datagenerator.h"

namespace {

// Вывод сообщений в консоль Windows с поддержкой UTF-8.
void LogInfo(const QString &message) {
#ifdef Q_OS_WIN
    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);

    DWORD console_mode = 0;
    if (console != INVALID_HANDLE_VALUE &&
        GetConsoleMode(console, &console_mode)) {
        const std::wstring wide_message = message.toStdWString();
        const std::wstring output = wide_message + L"\r\n";

        DWORD written = 0;
        WriteConsoleW(console, output.c_str(),
                      static_cast<DWORD>(output.size()),
                      &written, nullptr);
        return;
    }
#endif

    qInfo().noquote() << message;
}

}  // namespace

DeviceEmulator::DeviceEmulator(QObject *parent)
    : QObject(parent) {

    // Таймер переподключения: 5 секунд.
    reconnect_timer_.setInterval(5000);

    // Таймер отправки данных: срабатывает один раз,
    // затем перезапускается со случайной задержкой.
    send_timer_.setSingleShot(true);

    // Сигналы сокета.
    connect(&socket_, &QTcpSocket::connected,
            this, &DeviceEmulator::OnConnected);
    connect(&socket_, &QTcpSocket::readyRead,
            this, &DeviceEmulator::OnReadyRead);
    connect(&socket_, &QTcpSocket::disconnected,
            this, &DeviceEmulator::OnDisconnected);
    connect(&socket_, &QTcpSocket::errorOccurred,
            this, &DeviceEmulator::OnSocketError);

    // Сигналы таймеров.
    connect(&reconnect_timer_, &QTimer::timeout,
            this, &DeviceEmulator::TryConnect);
    connect(&send_timer_, &QTimer::timeout,
            this, &DeviceEmulator::SendRandomData);
}

void DeviceEmulator::Start() {
    LogInfo("Клиент запущен. Попытка подключения к localhost:12345...");
    TryConnect();
}

void DeviceEmulator::TryConnect() {
    if (socket_.state() == QAbstractSocket::ConnectedState) {
        return;
    }

    LogInfo("Подключение к серверу...");
    socket_.connectToHost("localhost", 12345);
}

void DeviceEmulator::OnConnected() {
    // Останавливаем таймер переподключения.
    reconnect_timer_.stop();

    // Сбрасываем состояние протокола.
    connection_acknowledged_ = false;
    data_sending_enabled_ = false;
    receive_buffer_.clear();

    LogInfo("Соединение установлено. Ожидание ConnectionAck...");
}

void DeviceEmulator::OnReadyRead() {
    // Накапливаем данные в буфере.
    receive_buffer_.append(socket_.readAll());

    // Разбираем все полные JSON-пакеты из буфера.
    while (true) {
        const int separator_index = receive_buffer_.indexOf('\n');
        if (separator_index == -1) break;

        const QByteArray packet =
            receive_buffer_.left(separator_index).trimmed();
        receive_buffer_.remove(0, separator_index + 1);

        if (packet.isEmpty()) continue;

        QJsonParseError parse_error;
        QJsonDocument doc = QJsonDocument::fromJson(packet, &parse_error);

        if (parse_error.error != QJsonParseError::NoError) {
            qWarning().noquote()
            << "Ошибка парсинга JSON от сервера:"
            << parse_error.errorString();
            continue;
        }

        ProcessServerMessage(doc.object());
    }
}

void DeviceEmulator::OnDisconnected() {
    LogInfo("Соединение потеряно. Переподключение через 5 секунд...");

    connection_acknowledged_ = false;
    data_sending_enabled_ = false;
    send_timer_.stop();
    receive_buffer_.clear();

    // Запускаем таймер переподключения.
    if (!reconnect_timer_.isActive()) {
        reconnect_timer_.start();
    }
}

void DeviceEmulator::OnSocketError(QAbstractSocket::SocketError error) {
    Q_UNUSED(error);

    // Если соединение не установлено, запускаем таймер переподключения.
    if (!reconnect_timer_.isActive() &&
        socket_.state() != QAbstractSocket::ConnectedState) {
        reconnect_timer_.start();
    }
}

void DeviceEmulator::SendRandomData() {
    if (!data_sending_enabled_) {
        return;
    }

    // Выбираем тип данных случайно.
    const int type_choice = QRandomGenerator::global()->bounded(0, 3);

    QJsonObject data;

    if (type_choice == 0) {
        data = DataGenerator::GenerateNetworkMetrics();
    } else if (type_choice == 1) {
        data = DataGenerator::GenerateDeviceStatus();
    } else {
        data = DataGenerator::GenerateLog();
    }

    // Отправляем данные.
    SendJson(data);

    // Проверяем пороги.
    CheckThresholds(data);

    // Планируем следующую отправку со случайной задержкой 0.01–0.1 сек.
    const int delay_ms = QRandomGenerator::global()->bounded(10, 101);
    send_timer_.start(delay_ms);
}

void DeviceEmulator::SendJson(const QJsonObject &json) {
    if (socket_.state() != QAbstractSocket::ConnectedState) {
        return;
    }

    QJsonDocument doc(json);
    QByteArray data = doc.toJson(QJsonDocument::Compact) + "\n";
    socket_.write(data);
}

void DeviceEmulator::ProcessServerMessage(const QJsonObject &json) {
    const QString type = json["type"].toString();

    if (type == "ConnectionAck") {
        connection_acknowledged_ = true;
        LogInfo("Получено подтверждение подключения (ConnectionAck).");
        LogInfo("Ожидание команды старта (StartCommand)...");

    } else if (type == "StartCommand") {
        // Принимаем StartCommand только после ConnectionAck.
        if (!connection_acknowledged_) {
            LogInfo("Команда старта получена до подтверждения подключения.");
            return;
        }

        data_sending_enabled_ = true;
        LogInfo("Получена команда старта. Начинаю отправку данных...");

        // Запускаем отправку с короткой задержкой.
        send_timer_.start(10);

    } else if (type == "StopCommand") {
        data_sending_enabled_ = false;
        send_timer_.stop();
        LogInfo("Получена команда остановки. Отправка данных прекращена.");

    } else if (type == "Configuration") {
        if (json.contains("cpu_threshold")) {
            cpu_threshold_ = json["cpu_threshold"].toInt();
        }
        if (json.contains("memory_threshold")) {
            memory_threshold_ = json["memory_threshold"].toInt();
        }
        if (json.contains("packet_loss_threshold")) {
            packet_loss_threshold_ = json["packet_loss_threshold"].toDouble();
        }

        LogInfo(QString("Получена конфигурация порогов: "
                        "CPU=%1%, MEM=%2%, Loss=%3%")
                    .arg(cpu_threshold_)
                    .arg(memory_threshold_)
                    .arg(packet_loss_threshold_ * 100.0));
    }
}

void DeviceEmulator::CheckThresholds(const QJsonObject &data) {
    const QString type = data["type"].toString();

    if (type == "NetworkMetrics") {
        const double packet_loss = data["packet_loss"].toDouble();

        if (packet_loss > packet_loss_threshold_) {
            const QString message =
                QString("WARNING: packet_loss %1% превышает порог %2%")
                    .arg(packet_loss * 100.0, 0, 'f', 2)
                    .arg(packet_loss_threshold_ * 100.0, 0, 'f', 2);

            SendJson(DataGenerator::GenerateWarningLog(message));
            LogInfo(message);
        }

    } else if (type == "DeviceStatus") {
        const int cpu = data["cpu_usage"].toInt();
        const int mem = data["memory_usage"].toInt();

        if (cpu > cpu_threshold_) {
            const QString message =
                QString("WARNING: CPU %1% превышает порог %2%")
                    .arg(cpu)
                    .arg(cpu_threshold_);

            SendJson(DataGenerator::GenerateWarningLog(message));
            LogInfo(message);
        }

        if (mem > memory_threshold_) {
            const QString message =
                QString("WARNING: Memory %1% превышает порог %2%")
                    .arg(mem)
                    .arg(memory_threshold_);

            SendJson(DataGenerator::GenerateWarningLog(message));
            LogInfo(message);
        }
    }
}