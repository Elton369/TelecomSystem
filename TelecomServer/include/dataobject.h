#ifndef DATAOBJECT_H
#define DATAOBJECT_H

#include <QString>
#include <QDateTime>
#include <QJsonObject>
#include <QMetaType>

// Пакет данных, полученный от клиента и подготовленный
// для отображения в таблице данных сервера.
struct DataObject {
    // Идентификатор клиента-отправителя.
    QString client_id;

    // Тип данных: "NetworkMetrics", "DeviceStatus" или "Log".
    QString type;

    // Распарсенное содержимое для отображения в таблице.
    QString parsed_content;

    // Временная метка получения пакета.
    QDateTime timestamp;

    // Исходный JSON для возможной дальнейшей обработки.
    QJsonObject raw_json;
};

// Регистрация типа для передачи через queued connection
// между потоками (ServerLogic -> GUI).
Q_DECLARE_METATYPE(DataObject)

#endif  // DATAOBJECT_H