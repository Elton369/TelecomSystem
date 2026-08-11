#ifndef SERVERLOGIC_H
#define SERVERLOGIC_H

#include <QObject>
#include <QTcpServer>
#include <QTcpSocket>
#include <QMap>
#include <QJsonObject>

// Ядро сетевой логики сервера.
// Работает в отдельном потоке (QThread), чтобы сетевое
// взаимодействие не блокировало графический интерфейс.
//
// Отвечает за:
// - приём входящих подключений (QTcpServer, порт 12345);
// - хранение активных сокетов в QMap<QString, QTcpSocket*>;
// - чтение и парсинг JSON-данных от клиентов;
// - отправку подтверждений (ConnectionAck) и управляющих команд
//   (StartCommand, StopCommand, Configuration);
// - оповещение GUI через сигналы.
class ServerLogic : public QObject {
    Q_OBJECT

public:
    explicit ServerLogic(QObject *parent = nullptr);
    ~ServerLogic() override;

    // Запуск сервера на указанном порту.
    void StartServer(quint16 port);

    // Остановка сервера, отключение всех клиентов.
    void StopServer();

    // Отправка команды старта всем подключённым клиентам.
    void SendStartToAll();

    // Отправка команды остановки всем подключённым клиентам.
    void SendStopToAll();

    // Отправка конфигурации пороговых значений всем клиентам.
    void SendConfigurationToAll(const QJsonObject &config);

signals:
    // Сигнал: клиент подключился.
    void ClientConnected(const QString &client_id,
                         const QString &ip_address,
                         int port);

    // Сигнал: клиент отключился.
    void ClientDisconnected(const QString &client_id);

    // Сигнал: получены данные от клиента.
    void DataReceived(const QString &client_id,
                      const QString &type,
                      const QString &parsed_content,
                      const QDateTime &timestamp);

    // Сигнал: сообщение для лога.
    void LogMessage(const QString &message);

private slots:
    // Обработка нового входящего подключения.
    void OnNewConnection();

    // Обработка готовности данных от клиента.
    void OnReadyRead();

    // Обработка отключения клиента.
    void OnClientDisconnected();

private:
    // Генерация уникального идентификатора клиента.
    QString GenerateClientId();

    // Отправка JSON-сообщения клиенту.
    void SendJsonToClient(QTcpSocket *socket, const QJsonObject &json);

    // Парсинг содержимого данных в строку для отображения.
    QString ParseDataContent(const QJsonObject &json, const QString &type);

    QTcpServer *server_;
    QMap<QString, QTcpSocket*> clients_;
    int next_client_id_;
};

#endif  // SERVERLOGIC_H