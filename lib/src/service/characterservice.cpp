#include "service/characterservice.h"

#include <dto/characterdto.h>

#include <QEventLoop>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>

#include <service/api/rickandmortyapi.h>

QList<CharacterDTO*> CharacterService::findByIds( const QStringList& ids ) const {

    QEventLoop wait;
    QJsonArray json;
    RickAndMortyAPI api;

    QObject::connect( &api, &RickAndMortyAPI::error, [&]( const QString& message ) {
        wait.exit( false );
    } );
    QObject::connect( &api, &RickAndMortyAPI::success, [&]( const QByteArray& data ) {
        json = QJsonDocument::fromJson( data ).array();
        wait.exit( true );
    } );

    api.findCharacters( ids );

    if ( !wait.exec() ) {
        throw std::runtime_error( "Falha ao buscar dados dos personagens" );
    }

    QList<CharacterDTO*> characters = {};

    for ( const QJsonValueRef& value : json ) {
        CharacterDTO* characterDTO = new CharacterDTO();
        characterDTO->fromJson( value.toObject() );

        characters.append( characterDTO );
    }

    std::sort( characters.begin(), characters.end(), []( const CharacterDTO* character01, const CharacterDTO* character02 ) -> bool {
        return character01->name().toLower() < character02->name().toLower();
    } );

    return characters;

}
