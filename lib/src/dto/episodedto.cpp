#include "dto/episodedto.h"

#include <dto/characterdto.h>

#include <QJsonObject>

EpisodeDTO::EpisodeDTO( QObject* parent ) :
    QObject{ parent },
    _id{ 0 },
    _name{ "" },
    _episode{ "" },
    _characters{} {}

EpisodeDTO::~EpisodeDTO() {
    qDeleteAll( _characters );
}

int EpisodeDTO::id() const {
    return _id;
}

void EpisodeDTO::setId( int id ) {
    if ( _id == id ) {
        return;
    }
    _id = id;
    emit idChanged();
}

QString EpisodeDTO::name() const {
    return _name;
}

void EpisodeDTO::setName( const QString& name ) {
    if ( _name == name ) {
        return;
    }
    _name = name;
    emit nameChanged();
}

QString EpisodeDTO::episode() const {
    return _episode;
}

void EpisodeDTO::setEpisode( const QString& episode ) {
    if ( _episode == episode ) {
        return;
    }
    _episode = episode;
    emit episodeChanged();
}

QList<CharacterDTO*> EpisodeDTO::characters() const {
    return _characters;
}

void EpisodeDTO::setCharacters( const QList<CharacterDTO*>& characters ) {
    _characters = characters;
    emit charactersChanged();
}

void EpisodeDTO::fromJson( const QJsonObject& json ) {

    _id = json["id"].toInt();
    _name = json["name"].toString();
    _episode = json["episode"].toString();

}
