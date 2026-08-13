#ifndef CLIENTINFO_H
#define CLIENTINFO_H

#include <QString>
#include <QByteArray>
#include <QTcpSocket>

// Информация о подключённом клиенте.
// Хранит идентификатор, сетевые параметры, сокет
// и буфер для накопления входящих данных.
struct ClientInfo {
    // Уникальный идентификатор, присваивается сервером.
    QString id;

    // IP-адрес клиента.
    QString ip_address;

    // Порт клиента.
    int port = 0;

    // Сокет для чтения и отправки данных.
    QTcpSocket *socket = nullptr;

    // Буфер для накопления входящих данных.
    // TCP — потоковый протокол, поэтому один readyRead()
    // может содержать часть JSON-пакета или несколько пакетов.
    QByteArray receive_buffer;

    // Флаг активности: true — подключён, false — отключён.
    bool is_active = true;
};

#endif  // CLIENTINFO_H