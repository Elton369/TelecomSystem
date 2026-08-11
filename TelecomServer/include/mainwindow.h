#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

class QQuickWidget;

// Главное окно сервера.
// Содержит QQuickWidget, в который загружается QML-интерфейс.
// Вся бизнес-логика вынесена в класс ServerLogic, работающий
// в отдельном потоке, чтобы не блокировать GUI.
class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override = default;

private:
    // Виджет для отображения QML-сцены внутри QMainWindow.
    // SizeRootObjectToView обеспечивает автоматическое масштабирование
    // QML-содержимого при изменении размеров окна.
    QQuickWidget *quick_widget_;
};

#endif  // MAINWINDOW_H