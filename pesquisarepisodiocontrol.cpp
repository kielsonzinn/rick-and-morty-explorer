#include "pesquisarepisodiocontrol.h"

#include <QDebug>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QNetworkReply>

PesquisarEpisodioControl::PesquisarEpisodioControl( QObject* parent ) :
    QObject{ parent },
    _networkManager( this ) {
    //TODO DEFINIR TIMEOUT PARA A RQUEST
}

void PesquisarEpisodioControl::doSearch( const QString& episodio ) {

    qInfo() << "PesquisarEpisodioControl::doSearch" << episodio;

    const int id = episodio.toInt();
    if ( id <= 0 ) {
        qWarning() << "PesquisarEpisodioControl::doSearch Id informado esta incorreto";
        emit messageFail( "Id do episodio informado esta incorreto" );
        return;
    }

    constexpr const char* URL_BASE = "https://rickandmortyapi.com/api/episode/%0";
    const QString dsUrl = QString( URL_BASE ).arg( id );

    qInfo() << "PesquisarEpisodioControl::doSearch [DS_URL]" << dsUrl;

    //TODO GARANTIR QUE AO TER LOADING EM TELA, ISSO AQUI NAO IRA TRAVAR O LOADING, CASO NECESSARIO USAR UM QtConcurrent::run

    QObject::disconnect( &_networkManager, &QNetworkAccessManager::finished, this, nullptr );
    QObject::connect( &_networkManager, &QNetworkAccessManager::finished, this, &PesquisarEpisodioControl::onFinishedRequestGetEpisodio );

    _networkManager.get( QNetworkRequest( QUrl( dsUrl ) ) );

}

void PesquisarEpisodioControl::onFinishedRequestGetEpisodio( QNetworkReply* reply ) {

    qInfo() << "PesquisarEpisodioControl::onFinishedRequestGetEpisodio end request";

    if ( reply->error() != QNetworkReply::NoError ) {
        qInfo() << "PesquisarEpisodioControl::onFinishedRequestGetEpisodio fail request [ERROR]" << reply->error() << "[ERROR_STRING]" << reply->errorString();
        emit messageFail( "Falha ao buscar dados do episodio" );
        return;
    }

    qInfo() << "PesquisarEpisodioControl::onFinishedRequestGetEpisodio success request";

    QByteArray data = reply->readAll();
    qDebug() << "PesquisarEpisodioControl::onFinishedRequestGetEpisodio [DATA]" << data;

    QJsonObject json = QJsonDocument::fromJson( data ).object();
    QJsonArray array = json["characters"].toArray();

    QStringList characters = {};

    for ( const QJsonValueRef& value : array ) {
        QString url = value.toString();
        const int pos = url.lastIndexOf( "/" );
        const QString id = url.mid( pos + 1 );
        characters.append( id );
    }

    searchCharacters( characters );

}

void PesquisarEpisodioControl::onFinishedRequestGetCharacters( QNetworkReply* reply ) {

    qInfo() << "PesquisarEpisodioControl::onFinishedRequestGetCharacters end request";

    if ( reply->error() != QNetworkReply::NoError ) {
        qInfo() << "PesquisarEpisodioControl::onFinishedRequestGetCharacters fail request [ERROR]" << reply->error() << "[ERROR_STRING]" << reply->errorString();
        emit messageFail( "Falha ao buscar dados dos personagens" );
        return;
    }

    qInfo() << "PesquisarEpisodioControl::onFinishedRequestGetCharacters success request";

    QByteArray data = reply->readAll();
    qDebug() << "PesquisarEpisodioControl::onFinishedRequestGetCharacters [HAS_DATA]" << ( !data.isEmpty() );

    QJsonArray array = QJsonDocument::fromJson( data ).array();

    QStringList characters = {};

    for ( const QJsonValueRef& value : array ) {
        QJsonObject obj = value.toObject();
        characters.append( obj["name"].toString() );
    }

    std::sort( characters.begin(), characters.end(), []( const QString& name01, const QString& name02 ) -> bool {
        return name01.toLower() < name02.toLower();
    } );

    emit charactersData( characters );

    qDebug() << "PesquisarEpisodioControl::onFinishedRequestGetCharacters [CHARACTERS]" << characters;

}

void PesquisarEpisodioControl::searchCharacters( const QStringList& ids ) {

    qInfo() << "PesquisarEpisodioControl::searchCharacters [IDS]" << ids;

    //TODO JOGAR ESSA URL FIXA QUE É IGUAL EM DUAS CHAMADAS PARA UM LOCAL SO
    constexpr const char* URL_BASE = "https://rickandmortyapi.com/api/character/%0";
    const QString dsUrl = QString( URL_BASE ).arg( ids.join( "," ) );

    qInfo() << "PesquisarEpisodioControl::searchCharacters [DS_URL]" << dsUrl;

    //TODO GARANTIR QUE AO TER LOADING EM TELA, ISSO AQUI NAO IRA TRAVAR O LOADING, CASO NECESSARIO USAR UM QtConcurrent::run

    QObject::disconnect( &_networkManager, &QNetworkAccessManager::finished, this, nullptr );
    QObject::connect( &_networkManager, &QNetworkAccessManager::finished, this, &PesquisarEpisodioControl::onFinishedRequestGetCharacters );

    _networkManager.get( QNetworkRequest( QUrl( dsUrl ) ) );

}
