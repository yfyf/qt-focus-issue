# plugin.pro
TEMPLATE = lib
CONFIG += plugin
TARGET = customplugin
QT += gui-private

HEADERS += custominputcontext.h plugin.h
SOURCES += custominputcontext.cpp plugin.cpp
OTHER_FILES += custom.json

DESTDIR = ../plugins/platforminputcontexts
