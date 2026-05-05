#include "data_simulator.h"
#include <QDebug>
#include <cmath>

DataSimulator::DataSimulator(QObject *parent)
    : QObject(parent)
    , m_timer(new QTimer(this))
    , m_speed(0)
    , m_batteryVoltage(48.0f)
    , m_batteryCurrent(0.0f)
    , m_batteryTemp(25.0f)
    , m_batterySOC(80)
    , m_motorTemp(30.0f)
    , m_minSpeed(0)
    , m_maxSpeed(120)
    , m_cycleCount(0)
{
    m_timer->setInterval(200); // 10 Hz
    connect(m_timer, &QTimer::timeout, this, &DataSimulator::generateData);
}

void DataSimulator::start()
{
    if (!m_timer->isActive()) {
        qDebug() << "DataSimulator: Uruchamianie trybu demo...";
        m_cycleCount = 0;
        m_timer->start();
    }
}

void DataSimulator::stop()
{
    if (m_timer->isActive()) {
        m_timer->stop();
        qDebug() << "DataSimulator: Zatrzymano tryb demo";
    }
}

void DataSimulator::generateData()
{
    m_cycleCount++;
    
    // === SYMULACJA PRĘDKOŚCI - BARDZIEJ DYNAMICZNA ===
    // Cykl: przyśpieszanie -> jazda -> hamowanie
    int phase = (m_cycleCount / 25) % 4; // Zmiana fazy co 5 sekund
    
    if (phase == 0) {
        // Faza 1: Przyśpieszanie
        m_speed += 3.0f;
        if (m_speed > m_maxSpeed) m_speed = m_maxSpeed;
    } else if (phase == 1) {
        // Faza 2: Stała prędkość
        float speedNoise = (QRandomGenerator::global()->bounded(20) - 10) * 0.5f;
        m_speed = m_maxSpeed + speedNoise;
    } else if (phase == 2) {
        // Faza 3: Hamowanie
        m_speed -= 4.0f;
        if (m_speed < 0) m_speed = 0;
    } else {
        // Faza 4: Stop
        m_speed = QRandomGenerator::global()->bounded(15);
    }
    
    uint16_t speed = static_cast<uint16_t>(std::max(0.0f, m_speed));
    emit speedReceived(speed);
    
    qDebug() << "DataSimulator: Prędkość =" << speed << "km/h, Faza =" << phase;
    
    // === SYMULACJA BATERII ===
    // Napięcie zmienia się z prędkością (większe obciążenie)
    m_batteryVoltage = 52.0f - (m_speed / m_maxSpeed) * 8.0f;
    m_batteryVoltage += (QRandomGenerator::global()->bounded(100) - 50) * 0.02f;
    emit batteryVoltageReceived(m_batteryVoltage);
    
    // Prąd zależy od prędkości
    m_batteryCurrent = (m_speed / m_maxSpeed) * 80.0f;
    m_batteryCurrent += (QRandomGenerator::global()->bounded(100) - 50) * 0.1f;
    emit batteryCurrentReceived(m_batteryCurrent);
    
    // Temperatura baterii rośnie z użyciem
    float tempTarget = 20.0f + (m_speed / m_maxSpeed) * 35.0f;
    m_batteryTemp += (tempTarget - m_batteryTemp) * 0.1f;
    emit batteryTempReceived(m_batteryTemp);
    
    qDebug() << "DataSimulator: Bateria: Temp =" << m_batteryTemp << "°C, Napięcie =" << m_batteryVoltage << "V";
    
    // SOC powoli spada (co 30 cykli, ~6 sekund)
    if (m_cycleCount % 30 == 0 && m_batterySOC > 10) {
        m_batterySOC--;
        qDebug() << "DataSimulator: Poziom baterii =" << m_batterySOC << "%";
    }
    emit batterySOCReceived(m_batterySOC);
    
    // === SYMULACJA SILNIKA ===
    // Temperatura silnika rośnie z prędkością
    float motorTempTarget = 25.0f + (m_speed / m_maxSpeed) * 50.0f;
    m_motorTemp += (motorTempTarget - m_motorTemp) * 0.15f;
    emit motorTempReceived(m_motorTemp);
    
    qDebug() << "DataSimulator: Temp silnika =" << m_motorTemp << "°C";
    
    // === SYMULACJA BŁĘDÓW ===
    // Co 100 cykli (~20s) losowy błąd
    if (m_cycleCount % 100 == 50) {
        int faultType = QRandomGenerator::global()->bounded(6);
        switch (faultType) {
            case 0:
                emit brakeFaultReceived(1);
                qDebug() << "DataSimulator: ⚠️ BŁĄD HAMULCA!";
                break;
            case 1:
                emit gasPedalFaultReceived(1);
                qDebug() << "DataSimulator: ⚠️ BŁĄD PEDAŁU GAZU!";
                break;
            case 2:
                emit inverterFaultReceived(2);
                qDebug() << "DataSimulator: ⚠️ BŁĄD FALOWNIKA!";
                break;
            case 3:
                emit engineFaultReceived(1);
                qDebug() << "DataSimulator: ⚠️ BŁĄD SILNIKA!";
                break;
            case 4:
                emit dashboardFaultReceived(1);
                qDebug() << "DataSimulator: ⚠️ BŁĄD DASHBOARDU!";
                break;
            case 5:
                emit telemetryFaultReceived(1);
                qDebug() << "DataSimulator: ⚠️ BŁĄD TELEMETRII!";
                break;
        }
    } else if (m_cycleCount % 100 == 80) {
        // Reset błędów
        emit brakeFaultReceived(0);
        emit gasPedalFaultReceived(0);
        emit inverterFaultReceived(0);
        emit engineFaultReceived(0);
        emit dashboardFaultReceived(0);
        emit telemetryFaultReceived(0);
        qDebug() << "DataSimulator: ✅ Wszystkie błędy wyczyszczone";
    }
    
    // === E-STOP ===
    // Co 200 cykli = ~40s
    if (m_cycleCount % 200 == 100) {
        emit eStopReceived(true);
        qWarning() << "DataSimulator: 🛑 E-STOP AKTYWNY!";
    } else if (m_cycleCount % 200 == 110) {
        emit eStopReceived(false);
        qDebug() << "DataSimulator: ✅ E-Stop reset";
    } else if (m_cycleCount % 50 == 0) {
        emit eStopReceived(false);
    }
}
