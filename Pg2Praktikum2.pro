QT       += core gui
QT += network

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    date.cpp \
    drache.cpp \
    drachenflug.cpp \
    drachenflugdialog.cpp \
    drachenreise.cpp \
    dragonmap.cpp \
    filmstudio.cpp \
    kartenszene.cpp \
    main.cpp \
    mainwindow.cpp \
    nachtlager.cpp \
    nachtlagerdialog.cpp \
    poi.cpp \
    reiseplan.cpp \
    suchergebnisdialog.cpp

HEADERS += \
    date.h \
    drache.h \
    drachenart.h \
    drachenflug.h \
    drachenflugdialog.h \
    drachenreise.h \
    dragonmap.h \
    filmstudio.h \
    json.hpp \
    kartenszene.h \
    mainwindow.h \
    nachtlager.h \
    nachtlagerdialog.h \
    poi.h \
    reiseplan.h \
    suchergebnisdialog.h

FORMS += \
    drachenflugdialog.ui \
    mainwindow.ui \
    nachtlagerdialog.ui \
    suchergebnisdialog.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

DISTFILES += \
    filmstudio.json \
    poi.json \
    test1.json

RESOURCES += \
    icons.qrc
