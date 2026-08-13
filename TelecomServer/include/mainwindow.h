#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QString>
#include <QJsonObject>

class QQuickWidget;
class SettingsDialog;

// Главное окно сервера.
// Содержит QQuickWidget, в который загружается QML-интерфейс.
// Предоставляет слоты для обновления таблиц и лога из ServerLogic.
// Также управляет диалогом настроек пороговых значений.
class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override = default;

    // Добавление клиента в таблицу клиентов.
    void AddClient(const QString &client_id,
                   const QString &ip_address,
                   int port,
                   const QString &status);

    // Обновление статуса клиента (подключён / отключён).
    void UpdateClientStatus(const QString &client_id, const QString &status);

    // Удаление клиента из таблицы (при отключении).
    void RemoveClient(const QString &client_id);

    // Добавление записи в таблицу данных.
    void AddData(const QString &client_id,
                 const QString &type,
                 const QString &content,
                 const QString &timestamp);

    // Добавление сообщения в лог событий.
    void AppendLog(const QString &message);

public slots:
    // Открывает модальный диалог настроек пороговых значений.
    // При подтверждении диалог эмитит ConfigurationChanged.
    void OpenSettingsDialog();

signals:
    // Сигнал: нажата кнопка запуска/остановки клиентов.
    // true — запустить, false — остановить.
    void StartStopClicked(bool start);

    // Сигнал: пользователь подтвердил новые настройки.
    // Содержит JSON-объект для рассылки клиентам.
    void ConfigurationChanged(const QJsonObject &config);

private:
    // Виджет для отображения QML-сцены внутри QMainWindow.
    QQuickWidget *quick_widget_;

    // Диалог настроек пороговых значений.
    // Создаётся лениво при первом открытии.
    SettingsDialog *settings_dialog_;
};

#endif  // MAINWINDOW_H