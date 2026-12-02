#include <QStringList>
#include <vector>
#include <QMap>
#include <QVariant>
#include "gestionestudenticontroller.h"


GestioneStudentiController::GestioneStudentiController(QObject *parent)
    : QObject{parent}
{}

int GestioneStudentiController::numeroStudenti() const
{
    return static_cast<int>(gestione.getStudenti().size());
}

QVariantList GestioneStudentiController::studenti() const
{
    QVariantList risultato;

    for (const auto &studente : gestione.getStudenti()) {
        QVariantMap riga;
        riga.insert("nome", QString::fromStdString(studente->getNome()));
        riga.insert("cognome", QString::fromStdString(studente->getCognome()));
        riga.insert("matricola", QString::fromStdString(studente->getMatricola()));
        riga.insert("media", studente->calcolaMedia());
        risultato.append(riga);
    }

    return risultato;
}

QVariantList GestioneStudentiController::cercaStudenti(const QString &frammento)
{
    QVariantList risultato;

    for (const auto& studente : gestione.cercaStudenti(frammento.toStdString())) {
        QVariantMap riga;
        riga.insert("nome", QString::fromStdString(studente->getNome()));
        riga.insert("cognome", QString::fromStdString(studente->getCognome()));
        riga.insert("matricola", QString::fromStdString(studente->getMatricola()));
        riga.insert("media", studente->calcolaMedia());
        risultato.append(riga);
    }

    return risultato;
}

QString GestioneStudentiController::aggiungiStudente(
    QString nome, QString cognome, QString matricola, QString votiTesto)
{
    std::vector<int> voti;

    if (!votiTesto.trimmed().isEmpty()) {
        const QStringList parti = votiTesto.split(',');
        for (const QString &parte : parti) {
            bool valido = false;
            const int voto = parte.trimmed().toInt(&valido);
            if (!valido)
                return QStringLiteral("Voto non numerico: %1").arg(parte);
            voti.push_back(voto);
        }
    }

    auto esito = gestione.inserisciStudente(Studente(
        nome.toStdString(), cognome.toStdString(), matricola.toStdString(), voti));

    if (!esito)
        return QString::fromStdString(esito.error());

    emit studentiChanged();

    return {};
}

QString GestioneStudentiController::aggiungiVoto(QString matricola, int voto)
{
    const auto esito = gestione.inserisciVoto(matricola.toStdString(), voto);
    if (!esito)
        return QString::fromStdString(esito.error());

    emit studentiChanged();
    return {};
}

QString GestioneStudentiController::mediaComplessiva() const
{
    const auto media = gestione.calcolaMediaComplessiva();
    if (!media)
        return QStringLiteral("---");

    return QString::number(*media, 'f', 2);
}


