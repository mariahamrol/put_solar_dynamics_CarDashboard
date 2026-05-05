#ifndef VEHICLE_DATA_MODEL_H
#define VEHICLE_DATA_MODEL_H

#include <QObject>

/**
 * @brief Model danych pojazdu - agreguje wszystkie dane z CAN bus
 * 
 * Ta klasa jest Q_PROPERTY based data model, który może być łatwo
 * używany w QML. Zawiera wszystkie dane pojazdu i emituje sygnały
 * przy każdej zmianie wartości.
 */
class VehicleDataModel : public QObject
{
    Q_OBJECT
    
    // Prędkość
    Q_PROPERTY(int carSpeed READ carSpeed WRITE setCarSpeed NOTIFY carSpeedChanged)
    
    // Bateria
    Q_PROPERTY(int batteryLevel READ batteryLevel WRITE setBatteryLevel NOTIFY batteryLevelChanged)
    Q_PROPERTY(qreal batteryTemp READ batteryTemp WRITE setBatteryTemp NOTIFY batteryTempChanged)
    Q_PROPERTY(qreal batteryVoltage READ batteryVoltage WRITE setBatteryVoltage NOTIFY batteryVoltageChanged)
    Q_PROPERTY(qreal batteryCurrent READ batteryCurrent WRITE setBatteryCurrent NOTIFY batteryCurrentChanged)
    
    // Silnik
    Q_PROPERTY(qreal motorTemp READ motorTemp WRITE setMotorTemp NOTIFY motorTempChanged)
    
    // Błędy (Faults) - każdy jako osobna wartość (0 = OK, >0 = błąd)
    Q_PROPERTY(int brakeFault READ brakeFault WRITE setBrakeFault NOTIFY brakeFaultChanged)
    Q_PROPERTY(int gasPedalFault READ gasPedalFault WRITE setGasPedalFault NOTIFY gasPedalFaultChanged)
    Q_PROPERTY(int inverterFault READ inverterFault WRITE setInverterFault NOTIFY inverterFaultChanged)
    Q_PROPERTY(int engineFault READ engineFault WRITE setEngineFault NOTIFY engineFaultChanged)
    Q_PROPERTY(int dashboardFault READ dashboardFault WRITE setDashboardFault NOTIFY dashboardFaultChanged)
    Q_PROPERTY(int telemetryFault READ telemetryFault WRITE setTelemetryFault NOTIFY telemetryFaultChanged)
    
    // E-Stop
    Q_PROPERTY(bool eStop READ eStop WRITE setEStop NOTIFY eStopChanged)
    
public:
    explicit VehicleDataModel(QObject *parent = nullptr);
    
    // Gettery
    int carSpeed() const { return m_carSpeed; }
    int batteryLevel() const { return m_batteryLevel; }
    qreal batteryTemp() const { return m_batteryTemp; }
    qreal batteryVoltage() const { return m_batteryVoltage; }
    qreal batteryCurrent() const { return m_batteryCurrent; }
    qreal motorTemp() const { return m_motorTemp; }
    int brakeFault() const { return m_brakeFault; }
    int gasPedalFault() const { return m_gasPedalFault; }
    int inverterFault() const { return m_inverterFault; }
    int engineFault() const { return m_engineFault; }
    int dashboardFault() const { return m_dashboardFault; }
    int telemetryFault() const { return m_telemetryFault; }
    bool eStop() const { return m_eStop; }
    
    // Settery
    void setCarSpeed(int speed);
    void setBatteryLevel(int level);
    void setBatteryTemp(qreal temp);
    void setBatteryVoltage(qreal voltage);
    void setBatteryCurrent(qreal current);
    void setMotorTemp(qreal temp);
    void setBrakeFault(int fault);
    void setGasPedalFault(int fault);
    void setInverterFault(int fault);
    void setEngineFault(int fault);
    void setDashboardFault(int fault);
    void setTelemetryFault(int fault);
    void setEStop(bool active);
    
signals:
    void carSpeedChanged();
    void batteryLevelChanged();
    void batteryTempChanged();
    void batteryVoltageChanged();
    void batteryCurrentChanged();
    void motorTempChanged();
    void brakeFaultChanged();
    void gasPedalFaultChanged();
    void inverterFaultChanged();
    void engineFaultChanged();
    void dashboardFaultChanged();
    void telemetryFaultChanged();
    void eStopChanged();
    
private:
    int m_carSpeed;
    int m_batteryLevel;
    qreal m_batteryTemp;
    qreal m_batteryVoltage;
    qreal m_batteryCurrent;
    qreal m_motorTemp;
    int m_brakeFault;
    int m_gasPedalFault;
    int m_inverterFault;
    int m_engineFault;
    int m_dashboardFault;
    int m_telemetryFault;
    bool m_eStop;
};

#endif // VEHICLE_DATA_MODEL_H
