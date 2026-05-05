#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QCommandLineParser>
#include "../network_controller/vehicle_data_model.h"
#include "../network_controller/network_controller.h"

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);
    app.setApplicationName("PUT Solar Dynamics Dashboard");
    app.setApplicationVersion("1.0");

    // Parsowanie argumentów linii komend
    QCommandLineParser parser;
    parser.setApplicationDescription("Dashboard pojazdu Solar Dynamics");
    parser.addHelpOption();
    parser.addVersionOption();
    
    QCommandLineOption demoOption(QStringList() << "d" << "demo",
                                  "Uruchom w trybie demo (bez CAN Hat)");
    parser.addOption(demoOption);
    
    QCommandLineOption interfaceOption(QStringList() << "i" << "interface",
                                       "Interfejs CAN (domyślnie: can0)",
                                       "interface",
                                       "can0");
    parser.addOption(interfaceOption);
    
    parser.process(app);
    
    bool demoMode = parser.isSet(demoOption);
    QString canInterface = parser.value(interfaceOption);

    // Utworzenie modelu danych pojazdu
    VehicleDataModel* vehicleData = new VehicleDataModel(&app);
    
    // Utworzenie kontrolera sieciowego
    NetworkController* networkController = new NetworkController(
        vehicleData, 
        canInterface,
        demoMode,
        &app
    );
    
    // Uruchomienie komunikacji
    if (!networkController->startCANCommunication()) {
        if (!demoMode) {
            qWarning() << "Nie można uruchomić komunikacji CAN. Spróbuj trybu demo: --demo";
            qWarning() << "Lub sprawdź interfejs CAN:" << canInterface;
        }
    }
    
    if (demoMode) {
        qDebug() << "===========================================";
        qDebug() << "  TRYB DEMO AKTYWNY";
        qDebug() << "  Symulowane dane bez hardware'u CAN";
        qDebug() << "===========================================";
    }

    QQmlApplicationEngine engine;
    
    // Udostępnienie modelu danych dla QML
    engine.rootContext()->setContextProperty("vehicleData", vehicleData);
    engine.rootContext()->setContextProperty("networkController", networkController);
    
    // Qt 5 - ładowanie z qrc
    const QUrl url(QStringLiteral("qrc:/Main.qml"));
    engine.load(url);
    
    if (engine.rootObjects().isEmpty())
        return -1;

    return app.exec();
}
