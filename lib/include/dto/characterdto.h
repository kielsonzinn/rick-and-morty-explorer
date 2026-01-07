#ifndef CHARACTERDTO_H
#define CHARACTERDTO_H

#include <QObject>

class CharacterDTO : public QObject {
    Q_OBJECT
    Q_PROPERTY( QString name READ name WRITE setName NOTIFY nameChanged FINAL )
public:
    explicit CharacterDTO( QObject* parent = nullptr );

    QString name() const;
    void setName( const QString& name );

    void fromJson( const QJsonObject& json );

signals:

    void nameChanged();

private:
    QString _name;

};

#endif // CHARACTERDTO_H
