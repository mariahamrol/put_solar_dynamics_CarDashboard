#include "vehicle_data_model.h"

VehicleDataModel::VehicleDataModel(QObject *parent)
    : QObject(parent)
    , m_carSpeed(0)
    , m_batteryLevel(0)
    , m_batteryTemp(0.0)
    , m_batteryVoltage(0.0)
    , m_batteryCurrent(0.0)
    , m_motorTemp(0.0)
    , m_brakeFault(0)
    , m_gasPedalFault(0)
    , m_inverterFault(0)
    , m_engineFault(0)
    , m_dashboardFault(0)
    , m_telemetryFault(0)
    , m_eStop(false)
{
}

void VehicleDataModel::setCarSpeed(int speed)
{
    if (m_carSpeed != speed) {
        m_carSpeed = speed;
        emit carSpeedChanged();
    }
}

void VehicleDataModel::setBatteryLevel(int level)
{
    if (m_batteryLevel != level) {
        m_batteryLevel = level;
        emit batteryLevelChanged();
    }
}

void VehicleDataModel::setBatteryTemp(qreal temp)
{
    if (qAbs(m_batteryTemp - temp) > 0.01) {
        m_batteryTemp = temp;
        emit batteryTempChanged();
    }
}

void VehicleDataModel::setBatteryVoltage(qreal voltage)
{
    if (qAbs(m_batteryVoltage - voltage) > 0.01) {
        m_batteryVoltage = voltage;
        emit batteryVoltageChanged();
    }
}

void VehicleDataModel::setBatteryCurrent(qreal current)
{
    if (qAbs(m_batteryCurrent - current) > 0.01) {
        m_batteryCurrent = current;
        emit batteryCurrentChanged();
    }
}

void VehicleDataModel::setMotorTemp(qreal temp)
{
    if (qAbs(m_motorTemp - temp) > 0.01) {
        m_motorTemp = temp;
        emit motorTempChanged();
    }
}

void VehicleDataModel::setBrakeFault(int fault)
{
    if (m_brakeFault != fault) {
        m_brakeFault = fault;
        emit brakeFaultChanged();
    }
}

void VehicleDataModel::setGasPedalFault(int fault)
{
    if (m_gasPedalFault != fault) {
        m_gasPedalFault = fault;
        emit gasPedalFaultChanged();
    }
}

void VehicleDataModel::setInverterFault(int fault)
{
    if (m_inverterFault != fault) {
        m_inverterFault = fault;
        emit inverterFaultChanged();
    }
}

void VehicleDataModel::setEngineFault(int fault)
{
    if (m_engineFault != fault) {
        m_engineFault = fault;
        emit engineFaultChanged();
    }
}

void VehicleDataModel::setTelemetryFault(int fault)
{
    if (m_telemetryFault != fault) {
        m_telemetryFault = fault;
        emit telemetryFaultChanged();
    }
}

void VehicleDataModel::setDashboardFault(int fault)
{
    if (m_dashboardFault != fault) {
        m_dashboardFault = fault;
        emit dashboardFaultChanged();
    }
}

void VehicleDataModel::setEStop(bool active)
{
    if (m_eStop != active) {
        m_eStop = active;
        emit eStopChanged();
    }
}
