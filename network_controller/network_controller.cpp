#include "network_controller.h"
#include <QDebug>

NetworkController::NetworkController(VehicleDataModel* dataModel, 
                                   const QString& canInterface,
                                   bool useDemoMode,
                                   QObject *parent)
    : QObject(parent)
    , m_dataModel(dataModel)
    , m_canReceiver(nullptr)
    , m_simulator(nullptr)
    , m_connectionTimer(new QTimer(this))
    , m_canInterface(canInterface)
    , m_isConnected(false)
    , m_demoMode(useDemoMode)
{
    m_connectionTimer->setInterval(5000); // 5 sekund
}

NetworkController::~NetworkController()
{
    stopCANCommunication();
}

bool NetworkController::startCANCommunication()
{
    // Tryb demo - użyj symulatora
    if (m_demoMode) {
        qDebug() << "NetworkController: Uruchamianie w trybie DEMO (bez CAN Hat)";
        
        m_simulator = new DataSimulator(this);
        connectSimulatorSignals();
        m_simulator->start();
        
        m_isConnected = true;
        emit connectionStatusChanged(true);
        qDebug() << "NetworkController: Symulator uruchomiony";
        return true;
    }
    
    // Tryb normalny - użyj prawdziwego CAN
    qDebug() << "NetworkController: Inicjalizacja komunikacji CAN na" << m_canInterface;
    
    m_canReceiver = new CANReceiver(m_canInterface, this);
    connectSignals();
    
    if (!m_canReceiver->initialize()) {
        QString error = m_canReceiver->getLastError();
        qCritical() << "NetworkController: Nie można uruchomić komunikacji CAN:" << error;
        emit communicationError(error);
        
        delete m_canReceiver;
        m_canReceiver = nullptr;
        return false;
    }
    
    m_isConnected = true;
    m_connectionTimer->start();
    emit connectionStatusChanged(true);
    
    qDebug() << "NetworkController: Komunikacja CAN uruchomiona na interfejsie" << m_canInterface;
    return true;
}

void NetworkController::stopCANCommunication()
{
    if (m_simulator) {
        m_simulator->stop();
        delete m_simulator;
        m_simulator = nullptr;
    }
    
    if (m_canReceiver) {
        m_canReceiver->stop();
        delete m_canReceiver;
        m_canReceiver = nullptr;
    }
    
    m_connectionTimer->stop();
    
    if (m_isConnected) {
        m_isConnected = false;
        emit connectionStatusChanged(false);
    }
    
    qDebug() << "NetworkController: Komunikacja zatrzymana";
}

bool NetworkController::isConnected() const
{
    if (m_demoMode) {
        return m_isConnected && m_simulator && m_simulator->isRunning();
    }
    return m_isConnected && m_canReceiver && m_canReceiver->isConnected();
}

void NetworkController::setDemoMode(bool enabled)
{
    if (m_demoMode != enabled) {
        stopCANCommunication();
        m_demoMode = enabled;
        qDebug() << "NetworkController: Tryb demo" << (enabled ? "włączony" : "wyłączony");
    }
}

void NetworkController::connectSignals()
{
    if (!m_canReceiver || !m_dataModel) {
        return;
    }
    
    qDebug() << "NetworkController: Łączenie sygnałów CAN...";
    
    connect(m_canReceiver, &CANReceiver::speedReceived,
            this, &NetworkController::onSpeedReceived);
    
    connect(m_canReceiver, &CANReceiver::batteryVoltageReceived,
            this, &NetworkController::onBatteryVoltageReceived);
    
    connect(m_canReceiver, &CANReceiver::batteryCurrentReceived,
            this, &NetworkController::onBatteryCurrentReceived);
    
    connect(m_canReceiver, &CANReceiver::batteryTempReceived,
            this, &NetworkController::onBatteryTempReceived);
    
    connect(m_canReceiver, &CANReceiver::batterySOCReceived,
            this, &NetworkController::onBatterySOCReceived);
    
    connect(m_canReceiver, &CANReceiver::motorTempReceived,
            this, &NetworkController::onMotorTempReceived);
    
    connect(m_canReceiver, &CANReceiver::brakeFaultReceived,
            this, &NetworkController::onBrakeFaultReceived);
    
    connect(m_canReceiver, &CANReceiver::gasPedalFaultReceived,
            this, &NetworkController::onGasPedalFaultReceived);
    
    connect(m_canReceiver, &CANReceiver::inverterFaultReceived,
            this, &NetworkController::onInverterFaultReceived);
    
    connect(m_canReceiver, &CANReceiver::engineFaultReceived,
            this, &NetworkController::onEngineFaultReceived);
    
    connect(m_canReceiver, &CANReceiver::dashboardFaultReceived,
            this, &NetworkController::onDashboardFaultReceived);
    
    connect(m_canReceiver, &CANReceiver::telemetryFaultReceived,
            this, &NetworkController::onTelemetryFaultReceived);
    
    connect(m_canReceiver, &CANReceiver::eStopReceived,
            this, &NetworkController::onEStopReceived);
}

void NetworkController::connectSimulatorSignals()
{
    if (!m_simulator || !m_dataModel) {
        return;
    }
    
    qDebug() << "NetworkController: Łączenie sygnałów symulatora...";
    
    connect(m_simulator, &DataSimulator::speedReceived,
            this, &NetworkController::onSpeedReceived);
    
    connect(m_simulator, &DataSimulator::batteryVoltageReceived,
            this, &NetworkController::onBatteryVoltageReceived);
    
    connect(m_simulator, &DataSimulator::batteryCurrentReceived,
            this, &NetworkController::onBatteryCurrentReceived);
    
    connect(m_simulator, &DataSimulator::batteryTempReceived,
            this, &NetworkController::onBatteryTempReceived);
    
    connect(m_simulator, &DataSimulator::batterySOCReceived,
            this, &NetworkController::onBatterySOCReceived);
    
    connect(m_simulator, &DataSimulator::motorTempReceived,
            this, &NetworkController::onMotorTempReceived);
    
    connect(m_simulator, &DataSimulator::brakeFaultReceived,
            this, &NetworkController::onBrakeFaultReceived);
    
    connect(m_simulator, &DataSimulator::gasPedalFaultReceived,
            this, &NetworkController::onGasPedalFaultReceived);
    
    connect(m_simulator, &DataSimulator::inverterFaultReceived,
            this, &NetworkController::onInverterFaultReceived);
    
    connect(m_simulator, &DataSimulator::engineFaultReceived,
            this, &NetworkController::onEngineFaultReceived);
    
    connect(m_simulator, &DataSimulator::dashboardFaultReceived,
            this, &NetworkController::onDashboardFaultReceived);
    
    connect(m_simulator, &DataSimulator::telemetryFaultReceived,
            this, &NetworkController::onTelemetryFaultReceived);
    
    connect(m_simulator, &DataSimulator::eStopReceived,
            this, &NetworkController::onEStopReceived);
}

// Sloty odbierające dane

void NetworkController::onSpeedReceived(uint16_t speed)
{
    m_dataModel->setCarSpeed(static_cast<int>(speed));
    m_connectionTimer->start();
}

void NetworkController::onBatteryVoltageReceived(float voltage)
{
    if (voltage >= 0 && voltage <= 100) {
        m_dataModel->setBatteryVoltage(static_cast<qreal>(voltage));
    }
}

void NetworkController::onBatteryCurrentReceived(float current)
{
    m_dataModel->setBatteryCurrent(static_cast<qreal>(current));
}

void NetworkController::onBatteryTempReceived(float temperature)
{
    if (temperature >= -40 && temperature <= 100) {
        m_dataModel->setBatteryTemp(static_cast<qreal>(temperature));
    }
}

void NetworkController::onBatterySOCReceived(uint8_t soc)
{
    if (soc <= 100) {
        m_dataModel->setBatteryLevel(static_cast<int>(soc));
    }
}

void NetworkController::onMotorTempReceived(float temperature)
{
    if (temperature >= -40 && temperature <= 150) {
        m_dataModel->setMotorTemp(static_cast<qreal>(temperature));
    }
}

void NetworkController::onBrakeFaultReceived(uint8_t fault_code)
{
    m_dataModel->setBrakeFault(static_cast<int>(fault_code));
    if (fault_code != 0) {
        qWarning() << "NetworkController: Błąd hamulca, kod:" << fault_code;
    }
}

void NetworkController::onGasPedalFaultReceived(uint8_t fault_code)
{
    m_dataModel->setGasPedalFault(static_cast<int>(fault_code));
    if (fault_code != 0) {
        qWarning() << "NetworkController: Błąd pedału gazu, kod:" << fault_code;
    }
}

void NetworkController::onInverterFaultReceived(uint8_t fault_code)
{
    m_dataModel->setInverterFault(static_cast<int>(fault_code));
    if (fault_code != 0) {
        qWarning() << "NetworkController: Błąd falownika, kod:" << fault_code;
    }
}

void NetworkController::onEngineFaultReceived(uint8_t fault_code)
{
    m_dataModel->setEngineFault(static_cast<int>(fault_code));
    if (fault_code != 0) {
        qWarning() << "NetworkController: Błąd silnika, kod:" << fault_code;
    }
}

void NetworkController::onDashboardFaultReceived(uint8_t fault_code)
{
    m_dataModel->setDashboardFault(static_cast<int>(fault_code));
    if (fault_code != 0) {
        qWarning() << "NetworkController: Błąd dashboardu, kod:" << fault_code;
    }
}

void NetworkController::onTelemetryFaultReceived(uint8_t fault_code)
{
    m_dataModel->setTelemetryFault(static_cast<int>(fault_code));
    if (fault_code != 0) {
        qWarning() << "NetworkController: Błąd telemetrii, kod:" << fault_code;
    }
}

void NetworkController::onEStopReceived(bool active)
{
    m_dataModel->setEStop(active);
    if (active) {
        qCritical() << "NetworkController: E-STOP AKTYWNY!";
    }
}

void NetworkController::validateData()
{
    // Dodatkowa walidacja danych
}
