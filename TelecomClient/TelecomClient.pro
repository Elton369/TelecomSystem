QT       += core network
QT       -= gui
TARGET   = TelecomClient
TEMPLATE = app
CONFIG   += c++17 cmd

INCLUDEPATH += $$PWD/include

SOURCES += \
    main.cpp \
    src/deviceemulator.cpp \
    src/datagenerator.cpp

HEADERS += \
    include/deviceemulator.h \
    include/datagenerator.h
