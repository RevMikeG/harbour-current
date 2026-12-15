TEMPLATE = app
TARGET = harbour-current
QT += quick network sql
CONFIG += sailfishapp c++11
SOURCES += src/main.cpp src/newsengine.cpp src/articleimages.cpp
HEADERS += src/newsengine.h src/ranking.h src/sources.h src/stories.h
DISTFILES += qml/harbour-current.qml qml/pages/NewsPage.qml qml/cover/CoverPage.qml qml/pages/CoveragePage.qml qml/pages/InterestsPage.qml qml/pages/ExplanationPage.qml qml/pages/SourcesPage.qml qml/pages/SearchPage.qml qml/pages/FollowingPage.qml harbour-current.desktop rpm/harbour-current.spec

# Explicit install targets for RPM packaging
 qmlfiles.path = /usr/share/harbour-current
 qmlfiles.files = qml
 INSTALLS += qmlfiles

# Experimental native inference; never enabled by default.
contains(CONFIG, current_e5) {
 CONFIG -= c++11
 CONFIG += c++17
 QMAKE_CXXFLAGS += -std=c++17
 DEFINES += CURRENT_WITH_E5
 SOURCES += src/e5encoder.cpp src/embeddingworker.cpp src/embeddingcache.cpp
 HEADERS += src/e5encoder.h src/embeddingworker.h src/embeddingcache.h src/semantic.h
 INCLUDEPATH += $$CURRENT_ORT_INCLUDE $$CURRENT_SP_INCLUDE
 LIBS += -L$$CURRENT_ORT_LIB -L$$CURRENT_SP_LIB -lonnxruntime -lsentencepiece
}

icon86.path = /usr/share/icons/hicolor/86x86/apps
icon86.files = $$PWD/icons/86x86/harbour-current.png
!exists($$PWD/icons/86x86/harbour-current.png): error("Generate launcher icons using scripts/render-icons.py first")
INSTALLS += icon86
icon108.path = /usr/share/icons/hicolor/108x108/apps
icon108.files = $$PWD/icons/108x108/harbour-current.png
!exists($$PWD/icons/108x108/harbour-current.png): error("Generate launcher icons using scripts/render-icons.py first")
INSTALLS += icon108
icon128.path = /usr/share/icons/hicolor/128x128/apps
icon128.files = $$PWD/icons/128x128/harbour-current.png
!exists($$PWD/icons/128x128/harbour-current.png): error("Generate launcher icons using scripts/render-icons.py first")
INSTALLS += icon128
icon172.path = /usr/share/icons/hicolor/172x172/apps
icon172.files = $$PWD/icons/172x172/harbour-current.png
!exists($$PWD/icons/172x172/harbour-current.png): error("Generate launcher icons using scripts/render-icons.py first")
INSTALLS += icon172
DISTFILES += icons/harbour-current.svg scripts/render-icons.py scripts/check-pulley-menus.py

DISTFILES += qml/pages/ArticlePage.qml

# ID-based catalogues compiled by the RPM build using lrelease -idbased.
DISTFILES += translations/harbour-current-en.ts translations/harbour-current-de.ts

DISTFILES += qml/pages/CustomSourcesPage.qml qml/pages/CustomSourcePage.qml
HEADERS += src/safenetwork.h

DISTFILES += qml/pages/OpmlPage.qml

DISTFILES += qml/pages/EditionsPage.qml

DISTFILES += qml/pages/SubscriptionsPage.qml qml/pages/PublicationPage.qml

DISTFILES += qml/pages/FeedHealthPage.qml
