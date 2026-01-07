#include "episodecontrol.h"

#include <memory>

#include <dto/characterdto.h>
#include <dto/episodedto.h>
#include <service/episodeservice.h>

EpisodeControl::EpisodeControl( QObject* parent ) :
    QObject{ parent } {}

void EpisodeControl::doSearch( const QString& text ) {

    const int id = text.toInt();

    if ( id <= 0 ) {
        emit searchFail( tr( "ID informado esta incorreto" ) );
        return;
    }

    try {

        std::unique_ptr<EpisodeDTO> episodeDTO( EpisodeService().findById( id ) );

        QStringList characters = {};
        for ( const CharacterDTO* characterDTO : episodeDTO->characters() ) {
            characters.append( characterDTO->name() );
        }
        emit charactersData( characters );

    } catch ( std::exception& e ) {

        emit searchFail( e.what() );

    }
}
