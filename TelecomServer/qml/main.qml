import QtQuick
import QtQuick.Controls

// Корневой элемент — Rectangle (Item), совместимый с QQuickWidget.
Rectangle {
    width: 1024
    height: 768
    color: "#1e1e2e"

    Text {
        anchors.centerIn: parent
        text: "Сервер запущен\n(Этап 1 — заглушка интерфейса)"
        color: "#cdd6f4"
        font.pixelSize: 24
        horizontalAlignment: Text.AlignHCenter
    }
}