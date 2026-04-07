#ifndef NETWORK_CONTROLLER_H
#define NETWORK_CONTROLLER_H

#include <QObject>
#include <QTimer>
#include "vehicle_data_model.h"
#include "data_simulator.h"
#include "../canbus_network/can_receiver.h"

/**
 * @brief Kontroler sieciowy - pośrednik między CAN bus a GUI
 * 
 * Ta klasa:
 * - Łączy CANReceiver z VehicleDataModel
 * - Przetwarza dane z CAN i aktualizuje model
 * - Może wykonywać dodatkową logikę (filtrowanie, walidację, obliczenia)
 * - Zarządza cyklem życia komunikacji CAN
 */
class NetworkController : public QObject
{
    Q_OBJECT
    
public:
    explicit NetworkController(VehicleDataModel* dataModel, 
                              const QString& canInterface,
                              bool useDemoMode = false,
                              QObject *parent = nullptr);
    ~NetworkController();
    
    bool startCANCommunication();
    void stopCANCommunication();
    bool isConnected() const;
    
    // Tryb demo
    void setDemoMode(bool enabled);
    bool isDemoMode() const { return m_demoMode; }
    
    VehicleDataModel* getDataModel() const { return m_dataModel; }
    
signals:
    void connectionStatusChanged(bool connected);
    void communicationError(const QString& error);
    
private slots:
    // Sloty odbierające dane z CANReceiver
    void onSpeedReceived(uint16_t speed);
    void onBatteryVoltageReceived(float voltage);
    void onBatteryCurrentReceived(float current);
    void onBatteryTempReceived(float temperature);
    void onBatterySOCReceived(uint8_t soc);
    void onMotorTempReceived(float temperature);
    
    // Sloty dla błędów
    void onBrakeFaultReceived(uint8_t fault_code);
    void onGasPedalFaultReceived(uint8_t fault_code);
    void onInverterFaultReceived(uint8_t fault_code);
    void onEngineFaultReceived(uint8_t fault_code);
    void onDashboardFaultReceived(uint8_t fault_code);
    void onTelemetryFaultReceived(uint8_t fault_code);
    
    // E-Stop
    void onEStopReceived(bool active);
    
private:
    void connectSignals();
    void connectSimulatorSignals();
    void validateData();
    
    VehicleDataModel* m_dataModel;
    CANReceiver* m_canReceiver;
    DataSimulator* m_simulator;
    QTimer* m_connectionTimer;
    QString m_canInterface;
    bool m_isConnected;
    bool m_demoMode;
};

#endif // NETWORK_CONTROLLER_H
