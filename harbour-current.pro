TEMPLATE = app
TARGET = harbour-current
QT += quick network sql
CONFIG += sailfishapp c++11
SOURCES += src/main.cpp src/newsengine.cpp
HEADERS += src/newsengine.h src/ranking.h src/sources.h src/stories.h
DISTFILES += qml/harbour-current.qml qml/pages/NewsPage.qml qml/cover/CoverPage.qml qml/pages/CoveragePage.qml qml/pages/InterestsPage.qml qml/pages/ExplanationPage.qml qml/pages/SourcesPage.qml qml/pages/SearchPage.qml qml/pages/FollowingPage.qml harbour-current.desktop rpm/harbour-current.spec

# Explicit install targets for RPM packaging
 target.path = /usr/bin
 qmlfiles.path = /usr/share/harbour-current
 qmlfiles.files = qml
 desktop.path = /usr/share/applications
 desktop.files = harbour-current.desktop
 INSTALLS += target qmlfiles desktop
