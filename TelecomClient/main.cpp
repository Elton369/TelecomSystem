#include <QCoreApplication>

#ifdef Q_OS_WIN
#include <windows.h>
#endif

#include "deviceemulator.h"

// Точка входа клиентского приложения.
// Создаёт эмулятор устройства и запускает цикл обработки событий.
int main(int argc, char *argv[]) {
#ifdef Q_OS_WIN
    // Устанавливаем UTF-8 для Windows-консоли,
    // чтобы русские сообщения отображались корректно.
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    QCoreApplication app(argc, argv);

    DeviceEmulator emulator;
    emulator.Start();

    return app.exec();
}