#include <QApplication>
#include "mainwindow.h"

// Точка входа серверного приложения.
// Создаёт главное окно с QML-интерфейсом и запускает цикл обработки событий.
int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    app.setApplicationName("Telecom Server");

    MainWindow main_window;
    main_window.show();

    return app.exec();
}