#ifndef SERVERLOGIC_H
#define SERVERLOGIC_H

#include <QObject>
#include <QTcpServer>
#include <QTcpSocket>
#include <QMap>
#include <QHash>
#include <QJsonObject>
#include <QDateTime>

#include "dataobject.h"
#include "clientinfo.h"

// Ядро сетевой логики сервера.
// Работает в отдельном потоке (QThread), чтобы не блокировать GUI.
//
// Отвечает за:
// - приём входящих подключений (QTcpServer, порт 12345);
// - хранение клиентов в QMap<QString, ClientInfo>;
// - накопление входящих данных в буферах и разбор
//   newline-delimited JSON-пакетов;
// - отправку ConnectionAck, StartCommand, StopCommand, Configuration;
// - оповещение GUI через сигналы.
class ServerLogic : public QObject {
    Q_OBJECT

public:
    explicit ServerLogic(QObject *parent = nullptr);
    ~ServerLogic() override;

    // Инициализация QTcpServer в текущем потоке.
    // Должна вызываться после запуска рабочего потока.
    void Initialize();

    // Запуск прослушивания порта.
    Q_INVOKABLE void StartServer(quint16 port);

    // Остановка сервера.
    Q_INVOKABLE void StopServer();

    // Отправка команды старта всем клиентам.
    Q_INVOKABLE void SendStartToAll();

    // Отправка команды остановки всем клиентам.
    Q_INVOKABLE void SendStopToAll();

    // Отправка конфигурации всем клиентам.
    Q_INVOKABLE void SendConfigurationToAll(const QJsonObject &config);

signals:
    // Клиент подключился.
    void ClientConnected(const QString &client_id,
                         const QString &ip_address,
                         int port);

    // Клиент отключился.
    void ClientDisconnected(const QString &client_id);

    // Получены данные от клиента.
    void DataReceived(const DataObject &data);

    // Сообщение для лога.
    void LogMessage(const QString &message);

private slots:
    // Обработка нового входящего подключения.
    void OnNewConnection();

    // Обработка данных от клиента.
    void OnReadyRead();

    // Обработка отключения клиента.
    void OnClientDisconnected();

private:
    // Генерация уникального ID клиента.
    QString GenerateClientId();

    // Поиск ID клиента по сокету через QHash.
    QString FindClientIdBySocket(QTcpSocket *socket) const;

    // Отправка JSON с newline-разделителем.
    void SendJsonToClient(QTcpSocket *socket, const QJsonObject &json);

    // Разбор одного полного JSON-пакета.
    void ProcessJsonPacket(const QString &client_id,
                           const QByteArray &packet);

    // Парсинг содержимого JSON в строку для таблицы.
    QString ParseDataContent(const QJsonObject &json, const QString &type);

    // Валидация JSON по типу данных.
    bool ValidateJson(const QJsonObject &json, QString *error_message) const;

    QTcpServer *server_;
    QMap<QString, ClientInfo> clients_;
    QHash<QTcpSocket*, QString> socket_to_client_id_;
    int next_client_id_;
};

#endif  // SERVERLOGIC_H