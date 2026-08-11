QT       += core gui network widgets quickwidgets
TARGET   = TelecomServer
TEMPLATE = app
CONFIG   += c++17

INCLUDEPATH += $$PWD/include

SOURCES += \
    main.cpp \
    src/mainwindow.cpp \
    src/serverlogic.cpp \
    src/settingsdialog.cpp

HEADERS += \
    include/mainwindow.h \
    include/serverlogic.h \
    include/clientinfo.h \
    include/dataobject.h \
    include/settingsdialog.h

RESOURCES += \
    resources.qrc