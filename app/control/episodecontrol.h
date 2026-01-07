#ifndef EPISODECONTROL_H
#define EPISODECONTROL_H

#include <QObject>

class EpisodeControl : public QObject {
    Q_OBJECT
public:
    explicit EpisodeControl( QObject* parent = nullptr );

    Q_INVOKABLE void doSearch( const QString& text );

signals:
    void searchFail( const QString& message );
    void searchSuccess();
    void charactersData( const QStringList& characters );

};

#endif // EPISODECONTROL_H
