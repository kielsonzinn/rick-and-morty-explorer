#ifndef EPISODESERVICE_H
#define EPISODESERVICE_H

#include <QJsonObject>

class EpisodeDTO;

class EpisodeService {

public:
    EpisodeDTO* findById( const int id ) const;

private:
    QStringList getCharactersIdsByEpisode( const QJsonObject& json ) const;

};

#endif // EPISODESERVICE_H
