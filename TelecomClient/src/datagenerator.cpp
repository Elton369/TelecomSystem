#include "datagenerator.h"

#include <QRandomGenerator>
#include <QStringList>
#include <QtGlobal>

QJsonObject DataGenerator::GenerateNetworkMetrics() {
    QJsonObject json;
    json["type"] = "NetworkMetrics";

    // Случайные значения в реалистичных диапазонах.
    const double bandwidth =
        QRandomGenerator::global()->generateDouble() * 900.0 + 100.0;
    const double latency =
        QRandomGenerator::global()->generateDouble() * 48.0 + 2.0;
    const double packet_loss =
        QRandomGenerator::global()->generateDouble() * 0.05;

    json["bandwidth"] = QString::number(bandwidth, 'f', 1).toDouble();
    json["latency"] = QString::number(latency, 'f', 1).toDouble();
    json["packet_loss"] = QString::number(packet_loss, 'f', 4).toDouble();

    return json;
}

QJsonObject DataGenerator::GenerateDeviceStatus() {
    QJsonObject json;
    json["type"] = "DeviceStatus";

    static int fake_uptime = 0;
    fake_uptime += QRandomGenerator::global()->bounded(1, 60);

    const int cpu =
        QRandomGenerator::global()->bounded(0, 101);
    const int memory =
        QRandomGenerator::global()->bounded(0, 101);

    json["uptime"] = fake_uptime;
    json["cpu_usage"] = cpu;
    json["memory_usage"] = memory;

    return json;
}

QJsonObject DataGenerator::GenerateLog() {
    QJsonObject json;
    json["type"] = "Log";

    // Выбираем длину сообщения: короткое, среднее или длинное.
    const int length_choice = QRandomGenerator::global()->bounded(0, 3);

    int target_length;
    if (length_choice == 0) {
        // Короткое: 10–49 символов.
        target_length = QRandomGenerator::global()->bounded(10, 50);
    } else if (length_choice == 1) {
        // Среднее: 50–200 символов.
        target_length = QRandomGenerator::global()->bounded(50, 201);
    } else {
        // Длинное: 200–400 символов.
        target_length = QRandomGenerator::global()->bounded(200, 401);
    }

    // Случайная важность.
    const QStringList severities = {"INFO", "WARNING", "ERROR"};
    const QString severity =
        severities.at(QRandomGenerator::global()->bounded(0, severities.size()));

    // Случайные префиксы сообщений.
    const QStringList prefixes = {
        "Interface eth0 state changed",
        "Packet received from gateway",
        "CPU temperature normal",
        "Memory allocation completed",
        "Connection to core network established",
        "Firmware check finished",
        "Signal strength measured",
        "DHCP lease renewed"
    };

    const QString prefix =
        prefixes.at(QRandomGenerator::global()->bounded(0, prefixes.size()));

    // Формируем сообщение нужной длины.
    const int random_length = qMax(0, target_length - prefix.length() - 2);
    QString message = prefix + ": " + GenerateRandomString(random_length);

    json["message"] = message;
    json["severity"] = severity;

    return json;
}

QJsonObject DataGenerator::GenerateWarningLog(const QString &message) {
    QJsonObject json;
    json["type"] = "Log";
    json["message"] = message;
    json["severity"] = "WARNING";
    return json;
}

QString DataGenerator::GenerateRandomString(int length) {
    const QString chars =
        "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
    QString result;
    result.reserve(length);

    for (int i = 0; i < length; ++i) {
        result.append(chars.at(QRandomGenerator::global()->bounded(0, chars.size())));
    }

    return result;
}