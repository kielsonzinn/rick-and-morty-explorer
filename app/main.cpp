#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QUrl>

#include "control/episodecontrol.h"

int main( int argc, char* argv[] ) {

    QGuiApplication app( argc, argv );

    QQmlApplicationEngine engine;

    qmlRegisterType<EpisodeControl>( "EpisodeControl", 1, 0, "EpisodeControl" );

    engine.load( QUrl( QStringLiteral( "qrc:/qml/main.qml" ) ) );

    return app.exec();
}
