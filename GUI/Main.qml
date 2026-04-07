import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Shapes 1.15


ApplicationWindow{
    visible: true
    width: 1024
    height: 600
    color: "black"
    title: "PUT Solar Dynamics, Dashboard"

    // Dane pojazdu są teraz dostarczane przez vehicleData (VehicleDataModel)
    // który jest połączony z CAN bus przez NetworkController
    
    // Używamy wartości bezpośrednio z vehicleData
    property int car_speed: vehicleData.carSpeed

    //Battery
    property int battery_level: vehicleData.batteryLevel
    property real battery_temp: vehicleData.batteryTemp
    property real battery_voltage: vehicleData.batteryVoltage
    property real battery_currrent: vehicleData.batteryCurrent
    
    //Motor
    property real motor_temp: vehicleData.motorTemp
    
    //Faults (0 = OK, >0 = błąd)
    property bool brake_fault: vehicleData.brakeFault > 0
    property bool gas_pedal_fault: vehicleData.gasPedalFault > 0
    property bool inverter_fault: vehicleData.inverterFault > 0
    property bool engine_fault: vehicleData.engineFault > 0
    
    //E-Stop
    property bool e_stop: vehicleData.eStop

    FontLoader {
        id: orbitronFont
        source: "qrc:/assets/fonts/Orbitron-VariableFont_wght.ttf"
    }

    Speedometer{
        id: carSpeed
        speed: car_speed
        maxSpeed: 200
        anchors.centerIn: parent
    }

    ComponentInfo {
        id: inverterDisplay
        anchors.bottom: parent.bottom
        anchors.left: carSpeed.right
        anchors.margins: 60
        temperature: motor_temp
        label: "Silnik"
        maxTemp: 70
    }

    TemperatureGauge{
        id: inverterTemp
        anchors.bottom: inverterDisplay.top
        anchors.horizontalCenter: inverterDisplay.horizontalCenter
        //anchors.bottomMargin: 20
        temperature: motor_temp
        maxTemp: 70
    }



    ComponentInfo {
        id: batteryDisplay
        anchors.bottom: parent.bottom
        anchors.right: carSpeed.left
        anchors.margins: 60
        temperature: battery_temp
        label: "Akumulator"
        maxTemp: 70
    }

    TemperatureGauge{
        id: betteryTemp
        anchors.bottom: batteryDisplay.top
        anchors.horizontalCenter: batteryDisplay.horizontalCenter
        //anchors.bottomMargin: 20
        temperature: battery_temp
        maxTemp: 70
    }

    Battery{
        id: carBattery
        anchors.horizontalCenter: carSpeed.horizontalCenter
        anchors.top: carSpeed.bottom
        anchors.margins: 30
        battery: 50
    }

    Row{
        anchors.bottom: carSpeed.top
        anchors.horizontalCenter: carSpeed.horizontalCenter
        anchors.margins: 30
        spacing: 20

        WarningIndicator{
            active: e_stop
            icon: "qrc:/assets/icons/engine.png"
            // E-STOP - najwyższy priorytet
        }

        WarningIndicator{
            active: battery_temp>40
            icon: "qrc:/assets/icons/high-temperature.png"
        }

        WarningIndicator{
            active: battery_level<20
            icon: "qrc:/assets/icons/low-battery_5001335.png"
        }

        WarningIndicator{
            active: brake_fault
            icon: "qrc:/assets/icons/brake-system-warning.png"
        }
        WarningIndicator{
            active: gas_pedal_fault
            icon: "qrc:/assets/icons/pedal.png"
        }
        WarningIndicator{
            active: inverter_fault
            icon: "qrc:/assets/icons/inverter.png"

        }
        WarningIndicator{
            active: engine_fault
            icon: "qrc:/assets/icons/engine.png"

        }
    }

    // Row{
    //     anchors.top: parent.top
    //     anchors.left: parent.left
    //     anchors.margins: 40
    //     spacing: 20

    //     InteractiveButtons{
    //         icon: "file:///C:/Users/marha/Documents/solar_dynamics/project/dashboard_qml/assets/icons/3b1e5683364d94cdd17cb2c42c937c5e.png"
    //     }

    //     InteractiveButtons{
    //         icon: "file:///C:/Users/marha/Documents/solar_dynamics/project/dashboard_qml/assets/icons/horn_638456.png"
    //     }
    // }
}


