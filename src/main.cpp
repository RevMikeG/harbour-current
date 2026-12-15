#include <sailfishapp.h>
#include <QGuiApplication>
#include <QQuickView>
#include <QQmlContext>
#include <QTranslator>
#include <QLocale>
#include <QDebug>
#include <QDir>
#include <QUrl>
#include "newsengine.h"
int main(int argc,char **argv) {
    QScopedPointer<QGuiApplication> app(SailfishApp::application(argc,argv));
    QString developmentRoot;
#ifdef CURRENT_WITH_E5
    developmentRoot=QString::fromLocal8Bit(qgetenv("CURRENT_DEV_ROOT"));
#endif
    const QString identity=developmentRoot.isEmpty()?"harbour-current":"harbour-current-e5-dev";
    app->setOrganizationName(identity);
    app->setApplicationName(identity);
    auto resource=[&](const QString &relative){
        return developmentRoot.isEmpty()?SailfishApp::pathTo(relative):QUrl::fromLocalFile(QDir(developmentRoot).filePath(relative));
    };
    QTranslator english, local;
    const QString directory=resource("translations").toLocalFile();
    if(english.load("harbour-current-en",directory))app->installTranslator(&english);
    else qWarning()<<"Current: English catalogue missing";
    if(QLocale::system().language()==QLocale::German && local.load("harbour-current-de",directory))app->installTranslator(&local);
    NewsEngine engine;
    QScopedPointer<QQuickView> view(SailfishApp::createView());
    view->rootContext()->setContextProperty("news", &engine);
    view->setSource(resource("qml/harbour-current.qml"));
    view->show();
    return app->exec();
}
