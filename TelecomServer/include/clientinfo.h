#ifndef CLIENTINFO_H
#define CLIENTINFO_H

#include <QString>
#include <QTcpSocket>

// Информация о подключённом клиенте.
// Используется для отображения в таблице клиентов и управления сокетами.
struct ClientInfo {
    // Уникальный идентификатор, присваивается сервером при подключении.
    QString id;

    // IP-адрес клиента в строковом представлении.
    QString ip_address;

    // Порт клиента, с которого установлено соединение.
    int port = 0;

    // Указатель на сокет для чтения и отправки данных.
    QTcpSocket *socket = nullptr;

    // Флаг активности: true — подключён, false — отключён.
    bool is_active = true;
};

#endif  // CLIENTINFO_H