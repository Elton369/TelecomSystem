#include "settingsdialog.h"

SettingsDialog::SettingsDialog(QWidget *parent) : QDialog(parent) {
    setWindowTitle("Настройка пороговых значений клиентов");
    resize(400, 300);
}