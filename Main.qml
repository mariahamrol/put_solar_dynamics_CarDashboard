import QtQuick
import QtQuick.Controls
import QtQuick.Shapes


ApplicationWindow{
    visible: true
    width: 1024
    height: 600
    color: "black"
    title: "PUT Solar Dynamics, Dashboard"

    //Check on can hat if those are binary or integer
    //Do i have to conert from one value to the other
    //All these values below you get from can bus

    property int car_speed: 50

    //Battery
    property int battery_level: 10
    property real battery_temp: 50
    property real battery_voltage: 45
    property real battery_currrent: 30
    //Inverter
    property real inverter_temp: 44
    property real inverter_voltage: 45
    property real inverter_currrent: 30
    //Faults
    property bool brake_fault: true
    property bool gas_pedal_fault: true
    property bool inverter_fault: true
    property bool engine_fault: true

    FontLoader {
        id: orbitronFont
        source: "file:///C:/Users/marha/Documents/solar_dynamics/project/dashboard_qml/assets/fonts/Orbitron-VariableFont_wght.ttf"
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
        temperature: inverter_temp
        label: "Falownik"
        maxTemp: 70
    }

    TemperatureGauge{
        id: inverterTemp
        anchors.bottom: inverterDisplay.top
        anchors.horizontalCenter: inverterDisplay.horizontalCenter
        //anchors.bottomMargin: 20
        temperature: battery_temp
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
            active: battery_temp>40
            icon: "file:///C:/Users/marha/Documents/solar_dynamics/project/dashboard_qml/assets/icons/high-temperature.png"
        }

        WarningIndicator{
            active: battery_level<20 //not sure if you need it just inform about improper temperature
            icon: "file:///C:/Users/marha/Documents/solar_dynamics/project/dashboard_qml/assets/icons/low-battery_5001335.png"
        }

        WarningIndicator{
            active: brake_fault
            icon: "file:///C:/Users/marha/Documents/solar_dynamics/project/dashboard_qml/assets/icons/brake-system-warning.png"
        }
        WarningIndicator{
            active: gas_pedal_fault
            icon: "file:///C:/Users/marha/Documents/solar_dynamics/project/dashboard_qml/assets/icons/pedal.png"
        }
        WarningIndicator{
            active: inverter_fault
            icon: "file:///C:/Users/marha/Documents/solar_dynamics/project/dashboard_qml/assets/icons/inverter.png"

        }
        WarningIndicator{
            active: engine_fault
            icon: "file:///C:/Users/marha/Documents/solar_dynamics/project/dashboard_qml/assets/icons/engine.png"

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


