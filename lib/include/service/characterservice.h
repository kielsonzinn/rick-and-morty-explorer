#ifndef CHARACTERSERVICE_H
#define CHARACTERSERVICE_H

#include <QStringList>

class CharacterDTO;

class CharacterService {

public:
    QList<CharacterDTO*> findByIds( const QStringList& ids ) const;

};

#endif // CHARACTERSERVICE_H
