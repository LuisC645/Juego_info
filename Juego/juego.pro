QT       += core gui multimedia

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

SOURCES += \
    core/audiomanager.cpp \
    core/gamelevel1.cpp \
    core/main.cpp \
    core/mainwindow.cpp \
    core/uimanager.cpp \
    entities/agent.cpp \
    entities/character.cpp \
    entities/commander.cpp \
    entities/projectile.cpp \
    entities/sower.cpp \
    visuals/charactersprite.cpp

HEADERS += \
    core/audiomanager.h \
    core/gamelevel1.h \
    core/gamestate.h \
    core/mainwindow.h \
    core/uimanager.h \
    entities/agent.h \
    entities/character.h \
    entities/commander.h \
    entities/entity.h \
    entities/projectile.h \
    entities/sower.h \
    visuals/charactersprite.h

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    resources.qrc
