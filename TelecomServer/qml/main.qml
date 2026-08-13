import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Rectangle {
    id: root
    width: 1100
    height: 768
    color: "#1e1e2e"

    // Цветовая схема
    property color bgPrimary: "#1e1e2e"
    property color bgSecondary: "#181825"
    property color bgHeader: "#313244"
    property color bgRowEven: "#1e1e2e"
    property color bgRowOdd: "#242438"
    property color textPrimary: "#cdd6f4"
    property color textSecondary: "#a6adc8"
    property color textLog: "#585b70"
    property color accentGreen: "#a6e3a1"
    property color accentRed: "#f38ba8"
    property color accentBlue: "#89b4fa"
    property color accentYellow: "#f9e2af"
    property color border: "#45475a"
    property color divider: "#585b70"

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 16
        spacing: 12

        // Верхняя панель
        RowLayout {
            Layout.fillWidth: true
            spacing: 8

            Text {
                text: "Telecom Server"
                color: textPrimary
                font.pixelSize: 22
                font.bold: true
                Layout.fillWidth: true
            }

            // Кнопка управления клиентами
            Rectangle {
                id: controlButton
                objectName: "controlButton"
                Layout.preferredWidth: 150
                Layout.preferredHeight: 30
                radius: 5

                property bool running: false

                signal toggled(bool running)

                color: running ? accentRed : accentGreen

                Text {
                    anchors.centerIn: parent
                    text: controlButton.running
                          ? "Остановить клиентов"
                          : "Запустить клиентов"
                    color: "#1e1e2e"
                    font.pixelSize: 12
                    font.bold: true
                }

                MouseArea {
                    anchors.fill: parent
                    hoverEnabled: true
                    cursorShape: Qt.PointingHandCursor

                    onEntered: controlButton.opacity = 0.85
                    onExited: controlButton.opacity = 1.0

                    onClicked: {
                        controlButton.running = !controlButton.running
                        controlButton.toggled(controlButton.running)
                    }
                }
            }

            // Кнопка открытия настроек
            Rectangle {
                id: settingsButton
                objectName: "settingsButton"
                Layout.preferredWidth: 100
                Layout.preferredHeight: 30
                radius: 5
                color: "#313244"

                signal clicked()

                Text {
                    anchors.centerIn: parent
                    text: "Настройки"
                    color: textPrimary
                    font.pixelSize: 12
                    font.bold: true
                }

                MouseArea {
                    anchors.fill: parent
                    hoverEnabled: true
                    cursorShape: Qt.PointingHandCursor

                    onEntered: settingsButton.opacity = 0.85
                    onExited: settingsButton.opacity = 1.0

                    onClicked: {
                        settingsButton.clicked()
                    }
                }
            }
        }

        // Таблицы
        RowLayout {
            Layout.fillWidth: true
            Layout.fillHeight: true
            spacing: 12

            // Левая таблица — Клиенты
            Rectangle {
                id: clientsTablePanel
                Layout.fillWidth: true
                Layout.fillHeight: true
                color: bgSecondary
                radius: 8
                border.color: border
                border.width: 1

                ColumnLayout {
                    anchors.fill: parent
                    spacing: 0

                    // Заголовок секции
                    Rectangle {
                        Layout.fillWidth: true
                        height: 32
                        color: "transparent"

                        Text {
                            anchors.left: parent.left
                            anchors.leftMargin: 14
                            anchors.verticalCenter: parent.verticalCenter
                            text: "■  Подключённые клиенты"
                            color: accentBlue
                            font.pixelSize: 13
                            font.bold: true
                        }
                    }

                    // Горизонтальный разделитель
                    Rectangle {
                        Layout.fillWidth: true
                        Layout.preferredHeight: 1
                        color: divider
                    }

                    // Заголовки колонок
                    Rectangle {
                        id: clientsTableHeader
                        Layout.fillWidth: true
                        Layout.preferredHeight: 32
                        color: bgHeader
                        Layout.leftMargin: 1
                        Layout.rightMargin: 1

                        Row {
                            anchors.fill: parent

                            Rectangle {
                                width: 50
                                height: parent.height
                                color: "transparent"
                                Text {
                                    anchors.centerIn: parent
                                    text: "ID"
                                    color: textPrimary
                                    font.bold: true
                                    font.pixelSize: 12
                                }
                            }

                            Rectangle { width: 1; height: parent.height; color: divider }

                            Rectangle {
                                width: parent.width - 50 - 70 - 100 - 3
                                height: parent.height
                                color: "transparent"
                                Text {
                                    anchors.centerIn: parent
                                    text: "IP-адрес"
                                    color: textPrimary
                                    font.bold: true
                                    font.pixelSize: 12
                                }
                            }

                            Rectangle { width: 1; height: parent.height; color: divider }

                            Rectangle {
                                width: 70
                                height: parent.height
                                color: "transparent"
                                Text {
                                    anchors.centerIn: parent
                                    text: "Порт"
                                    color: textPrimary
                                    font.bold: true
                                    font.pixelSize: 12
                                }
                            }

                            Rectangle { width: 1; height: parent.height; color: divider }

                            Rectangle {
                                width: 100
                                height: parent.height
                                color: "transparent"
                                Text {
                                    anchors.centerIn: parent
                                    text: "Статус"
                                    color: textPrimary
                                    font.bold: true
                                    font.pixelSize: 12
                                }
                            }
                        }
                    }

                    // Горизонтальный разделитель
                    Rectangle {
                        Layout.fillWidth: true
                        Layout.preferredHeight: 1
                        color: divider
                    }

                    // Список клиентов
                    ListView {
                        id: clientsList
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        clip: true
                        model: clientsModel

                        delegate: Item {
                            width: clientsList.width
                            height: 32

                            Rectangle {
                                anchors.fill: parent
                                color: index % 2 === 0 ? bgRowEven : bgRowOdd
                            }

                            Row {
                                anchors.fill: parent
                                anchors.leftMargin: 1
                                anchors.rightMargin: 1

                                Rectangle {
                                    width: 50
                                    height: parent.height
                                    color: "transparent"
                                    Text {
                                        anchors.centerIn: parent
                                        text: model.clientId
                                        color: textPrimary
                                        font.pixelSize: 12
                                    }
                                }

                                Rectangle { width: 1; height: parent.height; color: divider }

                                Rectangle {
                                    width: parent.width - 50 - 70 - 100 - 3
                                    height: parent.height
                                    color: "transparent"
                                    Text {
                                        anchors.verticalCenter: parent.verticalCenter
                                        anchors.left: parent.left
                                        anchors.leftMargin: 8
                                        text: model.ipAddress
                                        color: textSecondary
                                        font.pixelSize: 12
                                    }
                                }

                                Rectangle { width: 1; height: parent.height; color: divider }

                                Rectangle {
                                    width: 70
                                    height: parent.height
                                    color: "transparent"
                                    Text {
                                        anchors.verticalCenter: parent.verticalCenter
                                        anchors.left: parent.left
                                        anchors.leftMargin: 8
                                        text: model.port
                                        color: textSecondary
                                        font.pixelSize: 12
                                    }
                                }

                                Rectangle { width: 1; height: parent.height; color: divider }

                                Rectangle {
                                    width: 100
                                    height: parent.height
                                    color: "transparent"
                                    Text {
                                        anchors.verticalCenter: parent.verticalCenter
                                        anchors.left: parent.left
                                        anchors.leftMargin: 8
                                        text: model.status
                                        color: model.status === "Подключён" ? accentGreen : accentRed
                                        font.pixelSize: 12
                                        font.bold: true
                                    }
                                }
                            }

                            // Разделитель между строками
                            Rectangle {
                                anchors.bottom: parent.bottom
                                width: parent.width
                                height: 1
                                color: divider
                            }
                        }
                    }
                }

                // Внешний контур самой таблицы (без заголовка секции).
                Rectangle {
                    anchors.left: parent.left
                    anchors.right: parent.right
                    y: clientsTableHeader.y
                    height: parent.height - clientsTableHeader.y
                    color: "transparent"
                    border.color: border
                    border.width: 1
                    radius: 0
                    z: 10
                    enabled: false
                }
            }

            // Правая таблица — Данные
            Rectangle {
                id: dataTablePanel
                Layout.fillWidth: true
                Layout.fillHeight: true
                color: bgSecondary
                radius: 8
                border.color: border
                border.width: 1

                ColumnLayout {
                    anchors.fill: parent
                    spacing: 0

                    // Заголовок секции
                    Rectangle {
                        Layout.fillWidth: true
                        height: 32
                        color: "transparent"

                        Text {
                            anchors.left: parent.left
                            anchors.leftMargin: 14
                            anchors.verticalCenter: parent.verticalCenter
                            text: "■  Полученные данные"
                            color: accentYellow
                            font.pixelSize: 13
                            font.bold: true
                        }
                    }

                    // Горизонтальный разделитель
                    Rectangle {
                        Layout.fillWidth: true
                        Layout.preferredHeight: 1
                        color: divider
                    }

                    // Заголовки колонок
                    Rectangle {
                        id: dataTableHeader
                        Layout.fillWidth: true
                        Layout.preferredHeight: 32
                        color: bgHeader
                        Layout.leftMargin: 1
                        Layout.rightMargin: 1

                        Row {
                            anchors.fill: parent

                            Rectangle {
                                width: 50
                                height: parent.height
                                color: "transparent"
                                Text {
                                    anchors.centerIn: parent
                                    text: "ID"
                                    color: textPrimary
                                    font.bold: true
                                    font.pixelSize: 12
                                }
                            }

                            Rectangle { width: 1; height: parent.height; color: divider }

                            Rectangle {
                                width: 120
                                height: parent.height
                                color: "transparent"
                                Text {
                                    anchors.centerIn: parent
                                    text: "Тип данных"
                                    color: textPrimary
                                    font.bold: true
                                    font.pixelSize: 12
                                }
                            }

                            Rectangle { width: 1; height: parent.height; color: divider }

                            Rectangle {
                                width: parent.width - 50 - 120 - 80 - 3
                                height: parent.height
                                color: "transparent"
                                Text {
                                    anchors.centerIn: parent
                                    text: "Содержимое"
                                    color: textPrimary
                                    font.bold: true
                                    font.pixelSize: 12
                                }
                            }

                            Rectangle { width: 1; height: parent.height; color: divider }

                            Rectangle {
                                width: 80
                                height: parent.height
                                color: "transparent"
                                Text {
                                    anchors.centerIn: parent
                                    text: "Время"
                                    color: textPrimary
                                    font.bold: true
                                    font.pixelSize: 12
                                }
                            }
                        }
                    }

                    // Горизонтальный разделитель
                    Rectangle {
                        Layout.fillWidth: true
                        Layout.preferredHeight: 1
                        color: divider
                    }

                    // Список данных
                    ListView {
                        id: dataList
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        clip: true
                        model: dataModel

                        delegate: Item {
                            width: dataList.width
                            height: 32

                            Rectangle {
                                anchors.fill: parent
                                color: index % 2 === 0 ? bgRowEven : bgRowOdd
                            }

                            Row {
                                anchors.fill: parent
                                anchors.leftMargin: 1
                                anchors.rightMargin: 1

                                Rectangle {
                                    width: 50
                                    height: parent.height
                                    color: "transparent"
                                    Text {
                                        anchors.centerIn: parent
                                        text: model.clientId
                                        color: textPrimary
                                        font.pixelSize: 12
                                    }
                                }

                                Rectangle { width: 1; height: parent.height; color: divider }

                                Rectangle {
                                    width: 120
                                    height: parent.height
                                    color: "transparent"
                                    Text {
                                        anchors.verticalCenter: parent.verticalCenter
                                        anchors.left: parent.left
                                        anchors.leftMargin: 8
                                        text: model.dataType
                                        color: {
                                            switch(model.dataType) {
                                                case "NetworkMetrics": return accentBlue
                                                case "DeviceStatus": return accentYellow
                                                case "Log": return accentGreen
                                                default: return textPrimary
                                            }
                                        }
                                        font.pixelSize: 12
                                        font.bold: true
                                    }
                                }

                                Rectangle { width: 1; height: parent.height; color: divider }

                                Rectangle {
                                    width: parent.width - 50 - 120 - 80 - 3
                                    height: parent.height
                                    color: "transparent"

                                    Text {
                                        anchors.fill: parent
                                        anchors.leftMargin: 8
                                        anchors.rightMargin: 8
                                        verticalAlignment: Text.AlignVCenter
                                        text: model.content
                                        color: textSecondary
                                        font.pixelSize: 12
                                        elide: Text.ElideRight
                                        maximumLineCount: 1
                                        clip: true
                                    }

                                    MouseArea {
                                        anchors.fill: parent
                                        cursorShape: Qt.PointingHandCursor

                                        onDoubleClicked: {
                                            contentDialog.contentText = model.content
                                            contentDialog.dataType = model.dataType
                                            contentDialog.open()
                                        }
                                    }
                                }

                                Rectangle { width: 1; height: parent.height; color: divider }

                                Rectangle {
                                    width: 80
                                    height: parent.height
                                    color: "transparent"
                                    Text {
                                        anchors.verticalCenter: parent.verticalCenter
                                        anchors.left: parent.left
                                        anchors.leftMargin: 8
                                        text: model.timestamp
                                        color: textSecondary
                                        font.pixelSize: 12
                                    }
                                }
                            }

                            // Разделитель между строками
                            Rectangle {
                                anchors.bottom: parent.bottom
                                width: parent.width
                                height: 1
                                color: divider
                            }
                        }
                    }
                }

                // Внешний контур самой таблицы (без заголовка секции).
                Rectangle {
                    anchors.left: dataTablePanel.left
                    anchors.right: dataTablePanel.right
                    y: dataTableHeader.y
                    height: dataTablePanel.height - dataTableHeader.y
                    color: "transparent"
                    border.color: border
                    border.width: 1
                    radius: 0
                    z: 10
                    enabled: false
                }
            }
        }

        // Лог событий
        Rectangle {
            Layout.fillWidth: true
            Layout.preferredHeight: 140
            color: bgSecondary
            radius: 8
            border.color: border
            border.width: 1

            ColumnLayout {
                anchors.fill: parent
                spacing: 0

                Rectangle {
                    Layout.fillWidth: true
                    height: 32
                    color: "transparent"

                    Text {
                        anchors.left: parent.left
                        anchors.leftMargin: 14
                        anchors.verticalCenter: parent.verticalCenter
                        text: "■  Лог событий"
                        color: accentGreen
                        font.pixelSize: 13
                        font.bold: true
                    }
                }

                Rectangle {
                    Layout.fillWidth: true
                    Layout.preferredHeight: 1
                    color: divider
                }

                ScrollView {
                    Layout.fillWidth: true
                    Layout.fillHeight: true

                    TextArea {
                        id: logArea
                        readOnly: true
                        color: textLog
                        palette.base: bgSecondary
                        font.family: "Consolas"
                        font.pixelSize: 12
                        text: ""
                        padding: 10
                    }
                }
            }
        }
    }

    // Модели данных
    ListModel { id: clientsModel }
    ListModel { id: dataModel }

    // Функции
    function addClient(clientId, ipAddress, port, status) {
        clientsModel.append({ clientId: clientId, ipAddress: ipAddress, port: port, status: status })
    }

    function updateClientStatus(clientId, status) {
        for (var i = 0; i < clientsModel.count; i++) {
            if (clientsModel.get(i).clientId === clientId) {
                clientsModel.setProperty(i, "status", status)
                break
            }
        }
    }

    function removeClient(clientId) {
        for (var i = 0; i < clientsModel.count; i++) {
            if (clientsModel.get(i).clientId === clientId) {
                clientsModel.remove(i)
                break
            }
        }
    }

    function addData(clientId, dataType, content, timestamp) {
        dataModel.insert(0, { clientId: clientId, dataType: dataType, content: content, timestamp: timestamp })
        if (dataModel.count > 500) dataModel.remove(dataModel.count - 1)
    }

    function appendLog(message) {
        var now = new Date()
        var time = now.toLocaleTimeString("ru-RU", { hour: "2-digit", minute: "2-digit", second: "2-digit" })
        logArea.text += "[" + time + "] " + message + "\n"
        logArea.cursorPosition = logArea.length
    }

    // Окно просмотра полного содержимого сообщения.
    Dialog {
        id: contentDialog

        property string contentText: ""
        property string dataType: ""

        title: "Содержимое сообщения"
        width: Math.min(root.width - 80, 700)
        height: Math.min(root.height - 120, 400)
        anchors.centerIn: parent
        modal: true
        standardButtons: Dialog.Close

        // Тёмный фон окна.
        background: Rectangle {
            color: "#181825"
            radius: 10
            border.color: "#45475a"
            border.width: 1
        }

        // Заголовок окна.
        header: Rectangle {
            height: 40
            color: "transparent"

            Text {
                anchors.left: parent.left
                anchors.leftMargin: 16
                anchors.verticalCenter: parent.verticalCenter
                text: "Содержимое сообщения"
                color: textPrimary
                font.pixelSize: 15
                font.bold: true
            }
        }

        // Кнопка Close стилизована.
        footer: Rectangle {
            height: 50
            color: "transparent"

            Row {
                anchors.right: parent.right
                anchors.rightMargin: 16
                anchors.verticalCenter: parent.verticalCenter
                spacing: 8

                Button {
                    text: "Закрыть"

                    contentItem: Text {
                        text: "Закрыть"
                        color: textPrimary
                        font.pixelSize: 13
                        horizontalAlignment: Text.AlignHCenter
                        verticalAlignment: Text.AlignVCenter
                    }

                    background: Rectangle {
                        color: "#313244"
                        radius: 5
                    }

                    onClicked: {
                        contentDialog.close()
                    }
                }
            }
        }

        contentItem: Rectangle {
            color: "#11111b"
            radius: 6
            border.color: "#313244"

            ColumnLayout {
                anchors.fill: parent
                anchors.margins: 12
                spacing: 8

                // Тип данных.
                Rectangle {
                    Layout.fillWidth: true
                    height: 28
                    color: "transparent"

                    Text {
                        anchors.left: parent.left
                        anchors.verticalCenter: parent.verticalCenter
                        text: "Тип: " + contentDialog.dataType
                        color: accentBlue
                        font.pixelSize: 12
                        font.bold: true
                    }
                }

                // Разделитель.
                Rectangle {
                    Layout.fillWidth: true
                    Layout.preferredHeight: 1
                    color: "#313244"
                }

                // Текст сообщения.
                ScrollView {
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    clip: true

                    TextArea {
                        text: contentDialog.contentText
                        readOnly: true
                        wrapMode: TextArea.Wrap
                        selectByMouse: true
                        color: textSecondary
                        font.pixelSize: 13
                        padding: 10

                        background: Rectangle {
                            color: "transparent"
                        }
                    }
                }
            }
        }
    }

    Component.onCompleted: {
        appendLog("Интерфейс загружен. Ожидание подключений...")
    }
}