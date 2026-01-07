#ifndef PESQUISAREPISODIOCONTROL_H
#define PESQUISAREPISODIOCONTROL_H

#include <QObject>
#include <QNetworkAccessManager>

class PesquisarEpisodioControl : public QObject {
    Q_OBJECT
public:
    explicit PesquisarEpisodioControl( QObject* parent = nullptr );

    Q_INVOKABLE void doSearch( const QString& episodio );

signals:
    void messageFail( const QString& message );
    void charactersData( const QStringList& characters );

private slots:
    void onFinishedRequestGetEpisodio( QNetworkReply* reply );
    void onFinishedRequestGetCharacters( QNetworkReply* reply );

private:
    QNetworkAccessManager _networkManager; //TODO CRIAR UMA CLASSE PARA SIMPLIFICAR CHAMADAS PARA A API

    void searchCharacters( const QStringList& ids );

};

#endif // PESQUISAREPISODIOCONTROL_H
