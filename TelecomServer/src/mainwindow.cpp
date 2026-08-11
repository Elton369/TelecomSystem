#include "mainwindow.h"

#include <QQuickWidget>
#include <QUrl>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent),
    quick_widget_(new QQuickWidget(this)) {

    setWindowTitle("Telecom Server v1.0");
    resize(1024, 768);

    // Загружаем QML-сцену из ресурсов.
    quick_widget_->setSource(QUrl("qrc:/qml/main.qml"));
    quick_widget_->setResizeMode(QQuickWidget::SizeRootObjectToView);
    setCentralWidget(quick_widget_);
}