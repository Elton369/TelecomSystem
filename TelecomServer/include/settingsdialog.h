#ifndef SETTINGSDIALOG_H
#define SETTINGSDIALOG_H

#include <QDialog>

// Диалог настройки критических порогов для клиентов.
// Позволяет задать предельные значения метрик (CPU, память, потери пакетов),
// при превышении которых клиент должен отправлять предупреждающие
// Log-пакеты с severity = "WARNING".
// При сохранении сервер рассылает JSON-конфигурацию всем подключённым клиентам.
class SettingsDialog : public QDialog {
    Q_OBJECT

public:
    explicit SettingsDialog(QWidget *parent = nullptr);
};

#endif  // SETTINGSDIALOG_H