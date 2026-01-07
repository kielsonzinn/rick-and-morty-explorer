#ifndef RICKANDMORTYAPI_H
#define RICKANDMORTYAPI_H

#include <QNetworkAccessManager>
#include <QObject>

class RickAndMortyAPI : public QObject {
    Q_OBJECT
public:
    explicit RickAndMortyAPI( QObject* parent = nullptr );

    void findEpisode( const int episode );
    void findCharacters( const QStringList& ids );

signals:
    void error( const QString& message );
    void success( const QByteArray& data );

private slots:
    void onFinished( QNetworkReply* reply );

private:
    QNetworkAccessManager _networkManager;

};

#endif // RICKANDMORTYAPI_H
