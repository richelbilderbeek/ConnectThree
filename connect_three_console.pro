# Shows a game between three computers in the terminal
lessThan(QT_MAJOR_VERSION, 6): error("Connect Three needs Qt 6")

QT += core gui widgets

TARGET = connect_three_console
TEMPLATE = app
CONFIG += c++17

DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000

!wasm:!msvc {
  QMAKE_CXXFLAGS += -Wall -Wextra -Wshadow -Wnon-virtual-dtor -pedantic
}

include(connect_three.pri)

SOURCES += main.cpp

CONFIG += console
CONFIG -= app_bundle
