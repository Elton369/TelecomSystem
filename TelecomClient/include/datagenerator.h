#ifndef DATAGENERATOR_H
#define DATAGENERATOR_H

#include <QJsonObject>

// Генератор случайных JSON-пакетов данных.
// Все методы статические — создание экземпляра класса не требуется.
//
// Генерирует пакеты трёх типов:
// - NetworkMetrics: метрики сети (пропускная способность,
//   задержка, потери пакетов);
// - DeviceStatus: статус устройства (время работы, загрузка CPU,
//   использование памяти);
// - Log: текстовый лог с уровнем важности (INFO, WARNING, ERROR).
//
// Длина сообщений варьируется:
// - короткие: до 50 символов;
// - средние: 50–200 символов;
// - длинные: 200+ символов.
class DataGenerator {
public:
    static QJsonObject GenerateNetworkMetrics();
    static QJsonObject GenerateDeviceStatus();
    static QJsonObject GenerateLog();
};

#endif  // DATAGENERATOR_H