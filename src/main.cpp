#include <sailfishapp.h>
#include <QGuiApplication>
#include <QQuickView>
#include <QQmlContext>
#include "newsengine.h"
int main(int argc,char **argv) {
    QScopedPointer<QGuiApplication> app(SailfishApp::application(argc,argv));
    app->setOrganizationName("harbour-current");
    app->setApplicationName("harbour-current");
    NewsEngine engine;
    QScopedPointer<QQuickView> view(SailfishApp::createView());
    view->rootContext()->setContextProperty("news", &engine);
    view->setSource(SailfishApp::pathTo("qml/harbour-current.qml"));
    view->show();
    return app->exec();
}
