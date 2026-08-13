#include <QApplication>
#include <QThread>
#include <QDateTime>
#include "mainwindow.h"
#include "serverlogic.h"
#include "dataobject.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    app.setApplicationName("Telecom Server");

    // Регистрируем DataObject для передачи через queued connection.
    qRegisterMetaType<DataObject>("DataObject");

    MainWindow main_window;

    QThread network_thread;
    ServerLogic *server_logic = nullptr;

    // Создаём ServerLogic в контексте рабочего потока.
    QObject::connect(&network_thread, &QThread::started,
                     [&]() {
                         server_logic = new ServerLogic();
                         server_logic->Initialize();

                         // Сначала подключаем все сигналы.
                         QObject::connect(server_logic, &ServerLogic::ClientConnected,
                                          &main_window,
                                          [&main_window](const QString &client_id,
                                                         const QString &ip, int port) {
                                              main_window.AddClient(client_id, ip, port,
                                                                    "Подключён");
                                          });

                         QObject::connect(server_logic, &ServerLogic::ClientDisconnected,
                                          &main_window, &MainWindow::RemoveClient);

                         QObject::connect(server_logic, &ServerLogic::DataReceived,
                                          &main_window,
                                          [&main_window](const DataObject &data) {
                                              main_window.AddData(
                                                  data.client_id,
                                                  data.type,
                                                  data.parsed_content,
                                                  data.timestamp.toString("hh:mm:ss"));
                                          });

                         QObject::connect(server_logic, &ServerLogic::LogMessage,
                                          &main_window, &MainWindow::AppendLog);

                         QObject::connect(&main_window, &MainWindow::StartStopClicked,
                                          server_logic,
                                          [server_logic](bool start) {
                                              if (start) {
                                                  server_logic->SendStartToAll();
                                              } else {
                                                  server_logic->SendStopToAll();
                                              }
                                          });

                         // Теперь запускаем сервер — все сигналы уже подключены.
                         server_logic->StartServer(12345);
                     });

    // Корректная остановка.
    QObject::connect(&app, &QCoreApplication::aboutToQuit,
                     [&network_thread, &server_logic]() {
                         if (server_logic) {
                             QMetaObject::invokeMethod(server_logic, "StopServer",
                                                       Qt::BlockingQueuedConnection);
                         }
                         network_thread.quit();
                         network_thread.wait();
                         delete server_logic;
                         server_logic = nullptr;
                     });

    main_window.show();
    network_thread.start();

    return app.exec();
}