#ifndef GESTIONESTUDENTICONTROLLER_H
#define GESTIONESTUDENTICONTROLLER_H

#include <QObject>
#include <QString>
#include <QVariant>
#include "GestioneStudenti.hpp"

class GestioneStudentiController : public QObject
{
    Q_OBJECT
    Q_PROPERTY(int numeroStudenti READ numeroStudenti NOTIFY studentiChanged)
    Q_PROPERTY(QVariantList studenti READ studenti NOTIFY studentiChanged)
    Q_PROPERTY(QString mediaComplessiva READ mediaComplessiva NOTIFY studentiChanged)

public:
    int numeroStudenti() const;
    QVariantList studenti() const;
    explicit GestioneStudentiController(QObject *parent = nullptr);
    Q_INVOKABLE QString aggiungiStudente(
        QString nome, QString cognome, QString matricola, QString votiTesto);
    Q_INVOKABLE QString aggiungiVoto(QString matricola, int voto);
    Q_INVOKABLE QVariantList cercaStudenti(
        const QString &frammento);
    QString mediaComplessiva() const;

private:
    GestioneStudenti gestione;

signals:
    void studentiChanged();
};

#endif // GESTIONESTUDENTICONTROLLER_H
