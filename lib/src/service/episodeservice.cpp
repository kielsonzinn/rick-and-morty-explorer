#include "service/episodeservice.h"

#include <dto/characterdto.h>
#include <dto/episodedto.h>

#include <service/api/rickandmortyapi.h>

#include <QEventLoop>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>

#include <service/characterservice.h>

EpisodeDTO* EpisodeService::findById( const int id ) const {

    QEventLoop wait;
    QJsonObject json;
    RickAndMortyAPI api;

    QObject::connect( &api, &RickAndMortyAPI::error, [&]( const QString& message ) {
        wait.exit( false );
    } );
    QObject::connect( &api, &RickAndMortyAPI::success, [&]( const QByteArray& data ) {
        json = QJsonDocument::fromJson( data ).object();
        wait.exit( true );
    } );

    api.findEpisode( id );

    if ( !wait.exec() ) {
        throw std::runtime_error( "Falha ao buscar dados do episodio" );
    }

    QList<CharacterDTO*> characters = CharacterService().findByIds( getCharactersIdsByEpisode( json ) );

    EpisodeDTO* episodeDTO = new EpisodeDTO();
    episodeDTO->setCharacters( characters );
    episodeDTO->fromJson( json );

    return episodeDTO;

}

QStringList EpisodeService::getCharactersIdsByEpisode( const QJsonObject& json ) const {

    QStringList characters = {};
    QJsonArray array = json["characters"].toArray();

    for ( const QJsonValueRef& value : array ) {
        const QString url = value.toString();
        const int pos = url.lastIndexOf( "/" );
        const QString id = url.mid( pos + 1 );

        characters.append( id );
    }

    return characters;

}
