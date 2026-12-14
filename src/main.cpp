#include <sailfishapp.h>
#include <QGuiApplication>
#include <QQuickView>
#include <QQmlContext>
#include <QTranslator>
#include <QLocale>
#include <QDebug>
#include "newsengine.h"
int main(int argc,char **argv) {
    QScopedPointer<QGuiApplication> app(SailfishApp::application(argc,argv));
    app->setOrganizationName("harbour-current");
    app->setApplicationName("harbour-current");
    QTranslator english, local;
    const QString directory=SailfishApp::pathTo("translations").toLocalFile();
    if(english.load("harbour-current-en",directory))app->installTranslator(&english);
    else qWarning()<<"Current: English catalogue missing";
    if(QLocale::system().language()==QLocale::German && local.load("harbour-current-de",directory))app->installTranslator(&local);
    NewsEngine engine;
    QScopedPointer<QQuickView> view(SailfishApp::createView());
    view->rootContext()->setContextProperty("news", &engine);
    view->setSource(SailfishApp::pathTo("qml/harbour-current.qml"));
    view->show();
    return app->exec();
}
