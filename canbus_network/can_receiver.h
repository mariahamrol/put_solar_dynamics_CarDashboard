#ifndef CAN_RECEIVER_H
#define CAN_RECEIVER_H

#include <QObject>
#include <QSocketNotifier>
#include <linux/can.h>
#include <linux/can/raw.h>
#include "can_frame_definitions.h"

/**
 * @brief Klasa odpowiedzialna za niskopoziomową komunikację z CAN Hat przez SocketCAN
 * 
 * Ta klasa:
 * - Otwiera socket CAN (np. can0)
 * - Odbiera surowe ramki CAN
 * - Emituje sygnały Qt z odebranymi danymi
 * - Działa asynchronicznie dzięki QSocketNotifier
 */
class CANReceiver : public QObject
{
    Q_OBJECT
    
public:
    explicit CANReceiver(const QString& interface = "can0", QObject *parent = nullptr);
    ~CANReceiver();
    
    bool initialize();
    bool isConnected() const { return m_socket >= 0; }
    QString getLastError() const { return m_lastError; }
    
signals:
    // Sygnały dla poszczególnych typów wiadomości CAN
    void speedReceived(uint16_t speed_kmh);
    void batteryVoltageReceived(float voltage);
    void batteryCurrentReceived(float current);
    void batteryTempReceived(float temperature);
    void batterySOCReceived(uint8_t soc);
    void motorTempReceived(float temperature);
    
    // Błędy - osobne sygnały dla każdego typu
    void brakeFaultReceived(uint8_t fault_code);
    void gasPedalFaultReceived(uint8_t fault_code);
    void inverterFaultReceived(uint8_t fault_code);
    void engineFaultReceived(uint8_t fault_code);
    void dashboardFaultReceived(uint8_t fault_code);
    void telemetryFaultReceived(uint8_t fault_code);
    
    // E-Stop
    void eStopReceived(bool active);
    
    // Ogólny sygnał dla surowych ramek
    void rawFrameReceived(uint32_t can_id, const QByteArray& data);
    
    // Sygnał błędu
    void errorOccurred(const QString& error);
    
public slots:
    void stop();
    
private slots:
    void readCANData();
    
private:
    void parseCANFrame(const struct can_frame& frame);
    void closeSocket();
    
    template<typename T>
    T extractData(const uint8_t* data, size_t length);
    
    QString m_interface;
    int m_socket;
    QSocketNotifier* m_notifier;
    QString m_lastError;
};

#endif // CAN_RECEIVER_H
