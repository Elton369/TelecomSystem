#include "mainwindow.h"

#include <QQuickWidget>
#include <QQuickItem>
#include <QUrl>
#include <QDateTime>
#include <QVariant>
#include <QJsonObject>

#include "settingsdialog.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent),
    quick_widget_(new QQuickWidget(this)),
    settings_dialog_(nullptr) {

    setWindowTitle("Telecom Server v1.0");
    resize(1100, 768);

    // Загружаем QML-сцену из ресурсов.
    quick_widget_->setSource(QUrl("qrc:/qml/main.qml"));
    quick_widget_->setResizeMode(QQuickWidget::SizeRootObjectToView);
    setCentralWidget(quick_widget_);

    // Подключаем QML-кнопку управления клиентами.
    QObject *root = quick_widget_->rootObject();
    if (root) {
        QObject *button = root->findChild<QObject*>("controlButton");
        if (button) {
            QObject::connect(button, SIGNAL(toggled(bool)),
                             this, SIGNAL(StartStopClicked(bool)));
        }

        // Подключаем QML-кнопку настроек.
        QObject *settings_button = root->findChild<QObject*>("settingsButton");
        if (settings_button) {
            QObject::connect(settings_button, SIGNAL(clicked()),
                             this, SLOT(OpenSettingsDialog()));
        }
    }
}

void MainWindow::OpenSettingsDialog() {
    // Ленивое создание диалога при первом открытии.
    if (!settings_dialog_) {
        settings_dialog_ = new SettingsDialog(this);

        // Пробрасываем конфигурацию дальше — наружу из MainWindow.
        connect(settings_dialog_, &SettingsDialog::ConfigurationChanged,
                this, &MainWindow::ConfigurationChanged);
    }

    // Модальный диалог. Блокирует взаимодействие с главным окном
    // до закрытия, но не блокирует QTcpServer в другом потоке.
    settings_dialog_->exec();
}

void MainWindow::AddClient(const QString &client_id,
                           const QString &ip_address,
                           int port,
                           const QString &status) {
    QObject *root = quick_widget_->rootObject();
    if (!root) return;

    QVariant arg_client_id(client_id);
    QVariant arg_ip(ip_address);
    QVariant arg_port(QString::number(port));
    QVariant arg_status(status);

    QMetaObject::invokeMethod(
        root,
        "addClient",
        Q_ARG(QVariant, arg_client_id),
        Q_ARG(QVariant, arg_ip),
        Q_ARG(QVariant, arg_port),
        Q_ARG(QVariant, arg_status));
}

void MainWindow::UpdateClientStatus(const QString &client_id,
                                    const QString &status) {
    QObject *root = quick_widget_->rootObject();
    if (!root) return;

    QVariant arg_id(client_id);
    QVariant arg_status(status);

    QMetaObject::invokeMethod(
        root,
        "updateClientStatus",
        Q_ARG(QVariant, arg_id),
        Q_ARG(QVariant, arg_status));
}

void MainWindow::RemoveClient(const QString &client_id) {
    QObject *root = quick_widget_->rootObject();
    if (!root) return;

    QVariant arg_id(client_id);

    QMetaObject::invokeMethod(
        root,
        "removeClient",
        Q_ARG(QVariant, arg_id));
}

void MainWindow::AddData(const QString &client_id,
                         const QString &type,
                         const QString &content,
                         const QString &timestamp) {
    QObject *root = quick_widget_->rootObject();
    if (!root) return;

    QVariant arg_id(client_id);
    QVariant arg_type(type);
    QVariant arg_content(content);
    QVariant arg_time(timestamp);

    QMetaObject::invokeMethod(
        root,
        "addData",
        Q_ARG(QVariant, arg_id),
        Q_ARG(QVariant, arg_type),
        Q_ARG(QVariant, arg_content),
        Q_ARG(QVariant, arg_time));
}

void MainWindow::AppendLog(const QString &message) {
    QObject *root = quick_widget_->rootObject();
    if (!root) return;

    QVariant arg_msg(message);

    QMetaObject::invokeMethod(
        root,
        "appendLog",
        Q_ARG(QVariant, arg_msg));
}