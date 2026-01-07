#include "service/api/rickandmortyapi.h"

#include <QNetworkReply>

constexpr const char* URL_BASE = "https://rickandmortyapi.com/api/";

RickAndMortyAPI::RickAndMortyAPI( QObject* parent ) :
    QObject{ parent },
    _networkManager{ this } {

    //TODO DEFINIR UM TIMER PARA A REQUEST

    QObject::connect( &_networkManager, &QNetworkAccessManager::finished, this, &RickAndMortyAPI::onFinished );

}

void RickAndMortyAPI::findEpisode( const int episode ) {

    qInfo() << "RickAndMortyAPI::findEpisode [EPISODE]" << episode;

    const QString dsUrl = QString( URL_BASE ).append( "episode/%0" ).arg( episode );

    qInfo() << "RickAndMortyAPI::findEpisode [DS_URL]" << dsUrl;

    _networkManager.get( QNetworkRequest( QUrl( dsUrl ) ) );

}

void RickAndMortyAPI::findCharacters( const QStringList& ids ) {

    qInfo() << "RickAndMortyAPI::findCharacters [QT_IDS]" << ids.size();

    const QString dsUrl = QString( URL_BASE ).append( "character/%0" ).arg( ids.join( "," ) );

    qInfo() << "RickAndMortyAPI::findCharacters [DS_URL]" << dsUrl;

    _networkManager.get( QNetworkRequest( QUrl( dsUrl ) ) );

}

void RickAndMortyAPI::onFinished( QNetworkReply* reply ) {

    qInfo() << "RickAndMortyAPI::onFinished end request";

    if ( reply->error() != QNetworkReply::NoError ) {
        qInfo() << "RickAndMortyAPI::onFinished fail request [ERROR]" << reply->error() << "[ERROR_STRING]" << reply->errorString();
        emit error( "Falha ao efetuar busca de dados" );
        return;
    }

    qInfo() << "RickAndMortyAPI::onFinished success request";

    emit success( reply->readAll() );

}
