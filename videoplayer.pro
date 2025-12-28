QT += core gui multimedia multimediawidgets

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

TARGET = videoplayer
TEMPLATE = app

SOURCES += \
    videoplayer.cpp \
    main.cpp

HEADERS += \
    videoplayer.h
