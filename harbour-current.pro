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

# Experimental native inference; never enabled by default.
contains(CONFIG, current_e5) {
 DEFINES += CURRENT_WITH_E5
 SOURCES += src/e5encoder.cpp src/embeddingworker.cpp src/embeddingcache.cpp
 HEADERS += src/e5encoder.h src/embeddingworker.h src/embeddingcache.h src/semantic.h
 INCLUDEPATH += $$CURRENT_ORT_INCLUDE $$CURRENT_SP_INCLUDE
 LIBS += -L$$CURRENT_ORT_LIB -L$$CURRENT_SP_LIB -lonnxruntime -lsentencepiece
}
