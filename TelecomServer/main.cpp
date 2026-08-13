#include <QApplication>
#include <QThread>
#include <QDateTime>
#include <QJsonObject>
#include "mainwindow.h"
#include "serverlogic.h"
#include "dataobject.h"

// Точка входа серверного приложения.
// Создаёт главное окно с QML-интерфейсом,
// запускает ServerLogic в отдельном потоке,
// связывает сигналы и слоты между GUI и сетевой логикой.
int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    app.setApplicationName("Telecom Server");

    // Регистрация типов для передачи через queued connection
    // между рабочим потоком и GUI-потоком.
    qRegisterMetaType<DataObject>("DataObject");
    qRegisterMetaType<QJsonObject>("QJsonObject");

    // Главное окно — работает в GUI-потоке.
    MainWindow main_window;

    // Поток для сетевой логики.
    QThread network_thread;

    // Указатель на ServerLogic — создадим в рабочем потоке.
    ServerLogic *server_logic = nullptr;

    // Создаём ServerLogic в контексте рабочего потока.
    QObject::connect(&network_thread, &QThread::started,
                     [&]() {
                         server_logic = new ServerLogic();
                         server_logic->Initialize();

                         // Сначала подключаем все сигналы.

                         // Клиент подключился — добавляем в таблицу.
                         QObject::connect(server_logic, &ServerLogic::ClientConnected,
                                          &main_window,
                                          [&main_window](const QString &client_id,
                                                         const QString &ip, int port) {
                                              main_window.AddClient(client_id, ip, port,
                                                                    "Подключён");
                                          });

                         // Клиент отключился — удаляем из таблицы.
                         QObject::connect(server_logic, &ServerLogic::ClientDisconnected,
                                          &main_window, &MainWindow::RemoveClient);

                         // Получены данные — добавляем в таблицу данных.
                         QObject::connect(server_logic, &ServerLogic::DataReceived,
                                          &main_window,
                                          [&main_window](const DataObject &data) {
                                              main_window.AddData(
                                                  data.client_id,
                                                  data.type,
                                                  data.parsed_content,
                                                  data.timestamp.toString("hh:mm:ss"));
                                          });

                         // Лог-сообщение — выводим в лог.
                         QObject::connect(server_logic, &ServerLogic::LogMessage,
                                          &main_window, &MainWindow::AppendLog);

                         // Кнопка запуска/остановки клиентов.
                         QObject::connect(&main_window, &MainWindow::StartStopClicked,
                                          server_logic,
                                          [server_logic](bool start) {
                                              if (start) {
                                                  server_logic->SendStartToAll();
                                              } else {
                                                  server_logic->SendStopToAll();
                                              }
                                          });

                         // Настройки порогов — рассылаем клиентам.
                         QObject::connect(&main_window, &MainWindow::ConfigurationChanged,
                                          server_logic,
                                          [server_logic](const QJsonObject &config) {
                                              server_logic->SendConfigurationToAll(config);
                                          });

                         // Теперь, когда все сигналы подключены, запускаем сервер.
                         server_logic->StartServer(12345);
                     });

    // Корректная остановка при закрытии приложения.
    QObject::connect(&app, &QCoreApplication::aboutToQuit,
                     [&network_thread, &server_logic]() {
                         if (server_logic) {
                             // Вызываем StopServer в потоке ServerLogic.
                             QMetaObject::invokeMethod(server_logic, "StopServer",
                                                       Qt::BlockingQueuedConnection);
                         }
                         network_thread.quit();
                         network_thread.wait();
                         delete server_logic;
                         server_logic = nullptr;
                     });

    // Показываем окно и запускаем сетевой поток.
    main_window.show();
    network_thread.start();

    return app.exec();
}