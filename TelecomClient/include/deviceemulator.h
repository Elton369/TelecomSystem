#ifndef DEVICEEMULATOR_H
#define DEVICEEMULATOR_H

#include <QObject>

// Эмулятор сетевого устройства (клиент).
// Основной класс клиентского приложения. Отвечает за:
// - подключение к серверу (localhost:12345) с механизмом
//   переподключения каждые 5 секунд при обрыве связи;
// - прохождение рукопожатия: ожидание ConnectionAck,
//   затем ожидание StartCommand;
// - генерацию и отправку JSON-пакетов трёх типов
//   (NetworkMetrics, DeviceStatus, Log) со случайной задержкой
//   от 0.01 до 0.1 секунды;
// - обработку управляющих команд сервера
//   (StartCommand, StopCommand, Configuration);
// - мониторинг критических порогов и отправку предупреждающих
//   Log-пакетов при превышении.
class DeviceEmulator : public QObject {
    Q_OBJECT

public:
    explicit DeviceEmulator(QObject *parent = nullptr);
};

#endif  // DEVICEEMULATOR_H