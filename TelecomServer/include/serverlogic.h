#ifndef SERVERLOGIC_H
#define SERVERLOGIC_H

#include <QObject>

// Ядро сетевой логики сервера.
// Будет вынесено в отдельный поток (QThread), чтобы сетевое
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
};

#endif  // SERVERLOGIC_H