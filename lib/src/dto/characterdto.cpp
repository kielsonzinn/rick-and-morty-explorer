#include "dto/characterdto.h"

#include <QJsonObject>

CharacterDTO::CharacterDTO( QObject* parent ) :
    QObject{ parent },
    _name{ "" } {}

QString CharacterDTO::name() const {
    return _name;
}

void CharacterDTO::setName( const QString& name ) {
    if ( _name == name ) {
        return;
    }
    _name = name;
    emit nameChanged();
}

void CharacterDTO::fromJson( const QJsonObject& json ) {
    _name = json["name"].toString();
}
