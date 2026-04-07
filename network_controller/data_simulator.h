#ifndef DATA_SIMULATOR_H
#define DATA_SIMULATOR_H

#include <QObject>
#include <QTimer>
#include <QRandomGenerator>

/**
 * @brief Symulator danych pojazdu dla testowania bez hardware'u
 * 
 * Generuje realistyczne dane symulujące pojazd w ruchu.
 * Używaj gdy nie masz dostępu do CAN Hat.
 */
class DataSimulator : public QObject
{
    Q_OBJECT
    
public:
    explicit DataSimulator(QObject *parent = nullptr);
    
    void start();
    void stop();
    bool isRunning() const { return m_timer->isActive(); }
    
    // Konfiguracja symulacji
    void setUpdateInterval(int msec) { m_timer->setInterval(msec); }
    void setSpeedRange(int min, int max) { m_minSpeed = min; m_maxSpeed = max; }
    
signals:
    // Te same sygnały co CANReceiver
    void speedReceived(uint16_t speed_kmh);
    void batteryVoltageReceived(float voltage);
    void batteryCurrentReceived(float current);
    void batteryTempReceived(float temperature);
    void batterySOCReceived(uint8_t soc);
    void motorTempReceived(float temperature);
    
    void brakeFaultReceived(uint8_t fault_code);
    void gasPedalFaultReceived(uint8_t fault_code);
    void inverterFaultReceived(uint8_t fault_code);
    void engineFaultReceived(uint8_t fault_code);
    void dashboardFaultReceived(uint8_t fault_code);
    void telemetryFaultReceived(uint8_t fault_code);
    
    void eStopReceived(bool active);
    
private slots:
    void generateData();
    
private:
    QTimer* m_timer;
    
    // Symulowane wartości
    float m_speed;
    float m_batteryVoltage;
    float m_batteryCurrent;
    float m_batteryTemp;
    uint8_t m_batterySOC;
    float m_motorTemp;
    
    int m_minSpeed;
    int m_maxSpeed;
    int m_cycleCount;
};

#endif // DATA_SIMULATOR_H
