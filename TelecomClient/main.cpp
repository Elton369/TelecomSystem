#include <QCoreApplication>
#include <QTimer>
#include <QDebug>

int main(int argc, char *argv[]) {
    QCoreApplication app(argc, argv);

    qDebug() << "Telecom Client запущен.";
    qDebug() << "Ожидание подключения к серверу localhost:12345...";

    // Временная заглушка: автоматическое завершение через 2 секунды.
    QTimer::singleShot(2000, &app, &QCoreApplication::quit);

    return app.exec();
}