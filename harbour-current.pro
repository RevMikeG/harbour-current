TEMPLATE = app
TARGET = harbour-current
QT += quick network sql
CONFIG += sailfishapp c++11
SOURCES += src/main.cpp src/newsengine.cpp
HEADERS += src/newsengine.h
DISTFILES += qml/harbour-current.qml qml/pages/NewsPage.qml qml/cover/CoverPage.qml harbour-current.desktop rpm/harbour-current.spec
