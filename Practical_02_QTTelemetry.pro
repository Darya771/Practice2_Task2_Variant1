QT += widgets
CONFIG += c++17
TEMPLATE = app
TARGET = Practical_02_QTTelemetry
SOURCES += main.cpp mainwindow.cpp telemetry_record.cpp
HEADERS += mainwindow.h telemetry_record.h
win32-msvc*: QMAKE_CXXFLAGS += /utf-8
