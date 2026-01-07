#ifndef EPISODEDTO_H
#define EPISODEDTO_H

#include <QObject>

class CharacterDTO;

class EpisodeDTO : public QObject {
    Q_OBJECT
    Q_PROPERTY( int id READ id WRITE setId NOTIFY idChanged FINAL )
    Q_PROPERTY( QString name READ name WRITE setName NOTIFY nameChanged FINAL )
    Q_PROPERTY( QString episode READ episode WRITE setEpisode NOTIFY episodeChanged FINAL )
    Q_PROPERTY( QList<CharacterDTO*> characters READ characters WRITE setCharacters NOTIFY charactersChanged FINAL )
public:
    explicit EpisodeDTO( QObject* parent = nullptr );
    ~EpisodeDTO();

    int id() const;
    void setId( int id );

    QString name() const;
    void setName( const QString& name );

    QString episode() const;
    void setEpisode( const QString& episode );

    QList<CharacterDTO*> characters() const;
    void setCharacters( const QList<CharacterDTO*>& characters );

    void fromJson( const QJsonObject& json );

signals:
    void idChanged();
    void nameChanged();
    void episodeChanged();
    void charactersChanged();

private:
    int _id;
    QString _name;
    QString _episode;
    QList<CharacterDTO*> _characters;

};

#endif // EPISODEDTO_H
