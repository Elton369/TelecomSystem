#ifndef SETTINGSDIALOG_H
#define SETTINGSDIALOG_H

#include <QDialog>
#include <QJsonObject>

class QSpinBox;
class QDoubleSpinBox;

// Диалог настройки критических порогов для клиентов.
// Задаёт предельные значения CPU, памяти и потерь пакетов.
// При подтверждении эмитит сигнал ConfigurationChanged
// с готовым JSON-объектом для рассылки клиентам.
class SettingsDialog : public QDialog {
    Q_OBJECT

public:
    explicit SettingsDialog(QWidget *parent = nullptr);
    ~SettingsDialog() override = default;

    // Текущая конфигурация в виде JSON.
    QJsonObject GetConfiguration() const;

signals:
    // Эмитится при нажатии "Применить".
    void ConfigurationChanged(const QJsonObject &config);

private slots:
    // Обработка нажатия кнопки "Применить".
    void OnApplyClicked();

private:
    // Создание и настройка UI-элементов.
    void SetupUi();

    QSpinBox *cpu_threshold_;
    QSpinBox *memory_threshold_;
    QDoubleSpinBox *packet_loss_threshold_;
};

#endif  // SETTINGSDIALOG_H