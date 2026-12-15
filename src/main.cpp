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
#include <QLibrary>
#include <QFileInfo>
#include <QCoreApplication>
#include <cstring>
#include <iostream>
int main(int argc,char **argv) {
#ifdef CURRENT_WITH_E5
    if(argc > 1 && std::strcmp(argv[1],"--neural-worker")==0) {
        if(argc != 6) return 2;

        QString root = QStringLiteral("/usr/share/harbour-current/lib");
        if(!qgetenv("CURRENT_DEV_ROOT").isEmpty())
            root = QDir(QString::fromLocal8Bit(argv[0]))
                .absolutePath();
        if(!qgetenv("CURRENT_DEV_ROOT").isEmpty()) {
            root = QFileInfo(QString::fromLocal8Bit(argv[0]))
                .absolutePath() + "/lib";
        }

        QLibrary worker(QDir(root).filePath("libcurrent-neural.so"));
        worker.setLoadHints(QLibrary::PreventUnloadHint);

        using WorkerMain = int (*)(int,char **);
        auto entry = reinterpret_cast<WorkerMain>(
            worker.resolve("current_neural_main"));

        if(!entry) {
            std::cerr << "Current: neural library unavailable"
                      << std::endl;
            return 1;
        }

        argv[1] = argv[0];
        return entry(argc-1,argv+1);
    }
#endif
    QString developmentRoot;
#if defined(CURRENT_WITH_E5) || defined(CURRENT_DEV_CONTROL)
    developmentRoot=QString::fromLocal8Bit(qgetenv("CURRENT_DEV_ROOT"));
#endif
    QScopedPointer<QGuiApplication> app(developmentRoot.isEmpty()?SailfishApp::application(argc,argv):new QGuiApplication(argc,argv));
    if(!developmentRoot.isEmpty())qInfo()<<"Current: direct Qt development startup";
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
    QScopedPointer<QQuickView> view(developmentRoot.isEmpty()?SailfishApp::createView():new QQuickView);
    if(!developmentRoot.isEmpty())view->setResizeMode(QQuickView::SizeRootObjectToView);
    view->rootContext()->setContextProperty("news", &engine);
    view->setSource(resource("qml/harbour-current.qml"));
    if(view->status()==QQuickView::Error)return 1;
    if(developmentRoot.isEmpty())view->show();else view->showFullScreen();
    return app->exec();
}
