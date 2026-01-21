QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    Deadalive.cpp \
    Enemy.cpp \
    GreyjoySoldier.cpp \
    KingSlayer.cpp \
    LannisterSoldier.cpp \
    Melisandre.cpp \
    Mountain.cpp \
    NightKing.cpp \
    Obstacle.cpp \
    Player.cpp \
    Vesalion.cpp \
    Wilder.cpp \
    main.cpp \
    mainwindow.cpp \
    src.cpp

HEADERS += \
    Deadalive.h \
    Enemy.h \
    GreyjoySoldier.h \
    KingSlayer.h \
    LannisterSoldier.h \
    Melisandre.h \
    Mountain.h \
    NightKing.h \
    Obstacle.h \
    Player.h \
    Vesalion.h \
    Wilder.h \
    mainwindow.h

FORMS += \
    mainwindow.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    res.qrc
