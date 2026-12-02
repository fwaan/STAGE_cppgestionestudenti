#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QVariant>
#include "gestionestudenticontroller.h"

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);
    GestioneStudentiController controller;

    QQmlApplicationEngine engine;
    engine.setInitialProperties({
        {QStringLiteral("gestioneControllerService"), QVariant::fromValue(&controller)}
    });
    QObject::connect(
        &engine,
        &QQmlApplicationEngine::objectCreationFailed,
        &app,
        []() { QCoreApplication::exit(-1); },
        Qt::QueuedConnection);

    engine.loadFromModule("gestionestudenti", "Main");

    return QGuiApplication::exec();
}
