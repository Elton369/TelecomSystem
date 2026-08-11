#ifndef DATAOBJECT_H
#define DATAOBJECT_H

#include <QString>
#include <QDateTime>
#include <QJsonObject>

// Пакет данных, полученный от клиента и подготовленный для отображения
// в таблице данных сервера.
struct DataObject {
    // Идентификатор клиента-отправителя.
    QString client_id;

    // Тип данных: "NetworkMetrics", "DeviceStatus" или "Log".
    QString type;

    // Распарсенное содержимое для отображения в таблице.
    // Для NetworkMetrics и DeviceStatus — значения ключей через запятую.
    // Для Log — текст сообщения.
    QString parsed_content;

    // Временная метка получения пакета.
    QDateTime timestamp;

    // Исходный JSON-объект для возможной дальнейшей обработки.
    QJsonObject raw_json;
};

#endif  // DATAOBJECT_H