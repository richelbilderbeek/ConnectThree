# Tests for the game, with code coverage measured in CI
# Run with: ./connect_three_test
lessThan(QT_MAJOR_VERSION, 6): error("Connect Three needs Qt 6")

QT += core gui widgets

TARGET = connect_three_test
TEMPLATE = app
CONFIG += c++17

DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000

!wasm:!msvc {
  QMAKE_CXXFLAGS += -Wall -Wextra -Wshadow -Wnon-virtual-dtor -pedantic
}

include(connect_three.pri)

SOURCES += connect_three_test.cpp

SOURCES += \
    qtconnectthreegamedialog.cpp \
    qtconnectthreemenudialog.cpp \
    qtconnectthreewidget.cpp \
    qtselectplayerwidget.cpp \
    qtshowwinnerdialog.cpp

HEADERS += \
    qtconnectthreegamedialog.h \
    qtconnectthreemenudialog.h \
    qtconnectthreewidget.h \
    qtselectplayerwidget.h \
    qtshowwinnerdialog.h

FORMS += \
    qtconnectthreegamedialog.ui \
    qtconnectthreemenudialog.ui \
    qtshowwinnerdialog.ui

RESOURCES += \
    ConnectThree.qrc

QT += testlib
CONFIG += console
CONFIG -= app_bundle
