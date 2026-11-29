QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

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
    core/uimanager.h \
    entities/agent.h \
    entities/character.h \
    entities/commander.h \
    entities/entity.h \
    core/mainwindow.h \
    entities/projectile.h \
    entities/sower.h \
    visuals/charactersprite.h

FORMS += \
    mainwindow.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
