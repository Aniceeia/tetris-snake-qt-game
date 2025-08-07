TEMPLATE = app
TARGET = application

SOURCES += \
    ../../../brick_game/api/library_specifications.c \
    ../../../brick_game/tetris/backend.c \
    ../../../brick_game/snake/snakeModel.cc \
    ../../../brick_game/snake/snakeController.cc \
    main.cc \
    mainwindow.cc

HEADERS += \
    ../../../brick_game/api/library_specifications.h \
    ../../../brick_game/tetris/backend.h \
    ../../../brick_game/snake/snakeController.h \
    mainwindow.h

CONFIG += c++11 console
CONFIG -= app_bundle


LIBS += -lncurses


QT += widgets

FORMS += \
    mainwindow.ui
