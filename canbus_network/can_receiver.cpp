#include "can_receiver.h"
#include <QDebug>
#include <sys/socket.h>
#include <sys/ioctl.h>
#include <net/if.h>
#include <unistd.h>
#include <cstring>
#include <cerrno>

CANReceiver::CANReceiver(const QString& interface, QObject *parent)
    : QObject(parent)
    , m_interface(interface)
    , m_socket(-1)
    , m_notifier(nullptr)
{
}

CANReceiver::~CANReceiver()
{
    closeSocket();
}

bool CANReceiver::initialize()
{
    // Utworzenie socketu CAN
    m_socket = socket(PF_CAN, SOCK_RAW, CAN_RAW);
    if (m_socket < 0) {
        m_lastError = QString("Nie można utworzyć socketu CAN: %1").arg(strerror(errno));
        emit errorOccurred(m_lastError);
        return false;
    }
    
    // Pobranie indeksu interfejsu
    struct ifreq ifr;
    std::strcpy(ifr.ifr_name, m_interface.toStdString().c_str());
    if (ioctl(m_socket, SIOCGIFINDEX, &ifr) < 0) {
        m_lastError = QString("Nie można znaleźć interfejsu %1: %2")
                      .arg(m_interface)
                      .arg(strerror(errno));
        emit errorOccurred(m_lastError);
        closeSocket();
        return false;
    }
    
    // Powiązanie socketu z interfejsem CAN
    struct sockaddr_can addr;
    std::memset(&addr, 0, sizeof(addr));
    addr.can_family = AF_CAN;
    addr.can_ifindex = ifr.ifr_ifindex;
    
    if (bind(m_socket, (struct sockaddr*)&addr, sizeof(addr)) < 0) {
        m_lastError = QString("Nie można powiązać socketu z interfejsem %1: %2")
                      .arg(m_interface)
                      .arg(strerror(errno));
        emit errorOccurred(m_lastError);
        closeSocket();
        return false;
    }
    
    // Utworzenie notifiera do asynchronicznego odczytu
    m_notifier = new QSocketNotifier(m_socket, QSocketNotifier::Read, this);
    connect(m_notifier, &QSocketNotifier::activated, this, &CANReceiver::readCANData);
    m_notifier->setEnabled(true);
    
    qDebug() << "CANReceiver: Połączono z interfejsem" << m_interface;
    return true;
}

void CANReceiver::stop()
{
    if (m_notifier) {
        m_notifier->setEnabled(false);
    }
    closeSocket();
}

void CANReceiver::closeSocket()
{
    if (m_socket >= 0) {
        close(m_socket);
        m_socket = -1;
    }
    
    if (m_notifier) {
        delete m_notifier;
        m_notifier = nullptr;
    }
}

void CANReceiver::readCANData()
{
    struct can_frame frame;
    
    while (true) {
        ssize_t nbytes = read(m_socket, &frame, sizeof(struct can_frame));
        
        if (nbytes < 0) {
            if (errno == EAGAIN || errno == EWOULDBLOCK) {
                // Brak więcej danych
                break;
            }
            m_lastError = QString("Błąd odczytu z CAN: %1").arg(strerror(errno));
            emit errorOccurred(m_lastError);
            break;
        }
        
        if (nbytes < static_cast<ssize_t>(sizeof(struct can_frame))) {
            qWarning() << "CANReceiver: Niekompletna ramka CAN";
            continue;
        }
        
        // Przetworzenie ramki
        parseCANFrame(frame);
        
        // Emitowanie surowej ramki
        QByteArray data(reinterpret_cast<const char*>(frame.data), frame.can_dlc);
        emit rawFrameReceived(frame.can_id, data);
    }
}

void CANReceiver::parseCANFrame(const struct can_frame& frame)
{
    uint32_t can_id = frame.can_id & CAN_EFF_MASK;
    const uint8_t* data = frame.data;
    uint8_t length = frame.can_dlc;
    
    switch (can_id) {
        // === WIADOMOŚCI KRYTYCZNE ===
        
        case CANMessageIDs::BRAKE_FAULT:
            if (length >= 1) {
                emit brakeFaultReceived(data[0]);
            }
            break;
            
        case CANMessageIDs::E_STOP:
            if (length >= 1) {
                emit eStopReceived(data[0] != 0);
            }
            break;
            
        case CANMessageIDs::BATTERY_TEMP:
            if (length >= 4) {
                float temp;
                std::memcpy(&temp, data, sizeof(float));
                emit batteryTempReceived(temp);
            }
            break;
            
        case CANMessageIDs::ENGINE_FAULT:
            if (length >= 1) {
                emit engineFaultReceived(data[0]);
            }
            break;
            
        case CANMessageIDs::INVERTER_FAULT:
            if (length >= 1) {
                emit inverterFaultReceived(data[0]);
            }
            break;
            
        // === WIADOMOŚCI WYSOKIEGO PRIORYTETU ===
        
        case CANMessageIDs::SPEED:
            if (length >= 2) {
                uint16_t speed = (data[0] << 8) | data[1];
                emit speedReceived(speed);
            }
            break;
            
        case CANMessageIDs::GAS_PEDAL_FAULT:
            if (length >= 1) {
                emit gasPedalFaultReceived(data[0]);
            }
            break;
            
        // === WIADOMOŚCI FUNKCJONALNE ===
        
        case CANMessageIDs::MOTOR_TEMP:
            if (length >= 4) {
                float temp;
                std::memcpy(&temp, data, sizeof(float));
                emit motorTempReceived(temp);
            }
            break;
            
        case CANMessageIDs::BATTERY_VOLTAGE:
            if (length >= 4) {
                float voltage;
                std::memcpy(&voltage, data, sizeof(float));
                emit batteryVoltageReceived(voltage);
            }
            break;
            
        case CANMessageIDs::BATTERY_CURRENT:
            if (length >= 4) {
                float current;
                std::memcpy(&current, data, sizeof(float));
                emit batteryCurrentReceived(current);
            }
            break;
            
        case CANMessageIDs::BATTERY_SOC:
            if (length >= 1) {
                emit batterySOCReceived(data[0]);
            }
            break;
            
        case CANMessageIDs::DASHBOARD_FAULT:
            if (length >= 1) {
                emit dashboardFaultReceived(data[0]);
            }
            break;
            
        // === WIADOMOŚCI NISKIEGO PRIORYTETU ===
        
        case CANMessageIDs::TELEMETRY_FAULT:
            if (length >= 1) {
                emit telemetryFaultReceived(data[0]);
            }
            break;
            
        default:
            qDebug() << "CANReceiver: Nieznany ID ramki:" << Qt::hex << can_id;
            break;
    }
}
