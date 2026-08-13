#include "settingsdialog.h"

#include <QSpinBox>
#include <QDoubleSpinBox>
#include <QPushButton>
#include <QFormLayout>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>

SettingsDialog::SettingsDialog(QWidget *parent)
    : QDialog(parent),
    cpu_threshold_(nullptr),
    memory_threshold_(nullptr),
    packet_loss_threshold_(nullptr) {
    setWindowTitle("Настройка пороговых значений клиентов");
    setModal(true);
    SetupUi();
}

QJsonObject SettingsDialog::GetConfiguration() const {
    QJsonObject config;
    config["type"] = "Configuration";
    config["cpu_threshold"] = cpu_threshold_->value();
    config["memory_threshold"] = memory_threshold_->value();
    // Packet loss хранится в долях (0.0..1.0), как в метриках клиента.
    config["packet_loss_threshold"] = packet_loss_threshold_->value() / 100.0;
    return config;
}

void SettingsDialog::OnApplyClicked() {
    emit ConfigurationChanged(GetConfiguration());
    accept();
}

void SettingsDialog::SetupUi() {
    // Пороговые значения по умолчанию.
    cpu_threshold_ = new QSpinBox(this);
    cpu_threshold_->setRange(0, 100);
    cpu_threshold_->setValue(80);
    cpu_threshold_->setSuffix(" %");

    memory_threshold_ = new QSpinBox(this);
    memory_threshold_->setRange(0, 100);
    memory_threshold_->setValue(80);
    memory_threshold_->setSuffix(" %");

    packet_loss_threshold_ = new QDoubleSpinBox(this);
    packet_loss_threshold_->setRange(0.0, 100.0);
    packet_loss_threshold_->setDecimals(1);
    packet_loss_threshold_->setSingleStep(0.5);
    packet_loss_threshold_->setValue(5.0);
    packet_loss_threshold_->setSuffix(" %");

    // Форма с полями.
    QFormLayout *form = new QFormLayout;
    form->addRow("CPU критическое значение:", cpu_threshold_);
    form->addRow("Память критическое значение:", memory_threshold_);
    form->addRow("Потери пакетов критическое значение:", packet_loss_threshold_);

    // Кнопки.
    QPushButton *cancel_button = new QPushButton("Отмена", this);
    QPushButton *apply_button = new QPushButton("Применить", this);

    connect(cancel_button, &QPushButton::clicked,
            this, &QDialog::reject);
    connect(apply_button, &QPushButton::clicked,
            this, &SettingsDialog::OnApplyClicked);

    QHBoxLayout *buttons = new QHBoxLayout;
    buttons->addStretch();
    buttons->addWidget(cancel_button);
    buttons->addWidget(apply_button);

    QVBoxLayout *main_layout = new QVBoxLayout(this);
    main_layout->addLayout(form);
    main_layout->addSpacing(12);
    main_layout->addLayout(buttons);

    resize(400, 200);
}