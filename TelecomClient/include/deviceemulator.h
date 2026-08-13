#ifndef DEVICEEMULATOR_H
#define DEVICEEMULATOR_H

#include <QObject>
#include <QTcpSocket>
#include <QTimer>
#include <QJsonObject>

// Эмулятор сетевого устройства (клиент).
//
// Отвечает за:
// - подключение к серверу (localhost:12345);
// - переподключение каждые 5 секунд при обрыве;
// - рукопожатие: ожидание ConnectionAck, затем StartCommand;
// - генерацию и отправку JSON-пакетов трёх типов
//   со случайной задержкой 0.01–0.1 сек;
// - обработку команд сервера: Start, Stop, Configuration;
// - мониторинг порогов и отправку Warning-логов.
class DeviceEmulator : public QObject {
    Q_OBJECT

public:
    explicit DeviceEmulator(QObject *parent = nullptr);
    ~DeviceEmulator() override = default;

    // Запуск эмулятора: начало попыток подключения.
    void Start();

private slots:
    // Попытка подключения к серверу.
    void TryConnect();

    // Обработка успешного подключения.
    void OnConnected();

    // Обработка данных от сервера.
    void OnReadyRead();

    // Обработка отключения от сервера.
    void OnDisconnected();

    // Обработка ошибок сокета.
    void OnSocketError(QAbstractSocket::SocketError error);

    // Отправка случайного пакета данных.
    void SendRandomData();

private:
    // Отправка JSON-сообщения на сервер.
    void SendJson(const QJsonObject &json);

    // Обработка команды от сервера.
    void ProcessServerMessage(const QJsonObject &json);

    // Проверка порогов и отправка Warning при превышении.
    void CheckThresholds(const QJsonObject &data);

    QTcpSocket socket_;
    QTimer reconnect_timer_;
    QTimer send_timer_;

    // Буфер для накопления входящих данных от сервера.
    // TCP — потоковый протокол, поэтому один readyRead()
    // может содержать часть JSON-пакета или несколько пакетов.
    QByteArray receive_buffer_;

    bool connection_acknowledged_ = false;
    bool data_sending_enabled_ = false;

    // Пороговые значения (обновляются через Configuration).
    int cpu_threshold_ = 80;
    int memory_threshold_ = 80;
    double packet_loss_threshold_ = 0.05;
};

#endif  // DEVICEEMULATOR_H