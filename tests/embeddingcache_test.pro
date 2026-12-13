TEMPLATE = app
QT += core sql
QT -= gui
CONFIG += console c++11
SOURCES += embeddingcache_test.cpp ../src/embeddingcache.cpp
HEADERS += ../src/embeddingcache.h ../src/semantic.h
