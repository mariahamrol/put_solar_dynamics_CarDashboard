import QtQuick
import QtQuick.Controls
import QtQuick.Shapes


ApplicationWindow{
    visible: true
    width: 1024
    height: 600
    color: "black"
    title: "PUT Solar Dynamics, Dashboard"

    property int car_speed: 50
    property int battery_level: 10
    property real battery_temp: 50
    property real inverter_temp: 60
    property bool brake_fault: true

    FontLoader {
        id: orbitronFont
        source: "file:///C:/Users/marha/Documents/solar_dynamics/dashboard_qml/assets/fonts/Orbitron-VariableFont_wght.ttf"
    }

    Battery{
        id: carBattery
        battery: battery_level
        anchors.left: parent.left
        anchors.bottom: parent.bottom
        anchors.margins: 40
    }

    Speedometer{
        id: carSpeed
        speed: car_speed
        maxSpeed: 200
        anchors.centerIn: parent
    }

    TemperatureGauge {
        anchors.right: parent.right
        anchors.bottom: parent.bottom
        anchors.margins: 30
        temperature: battery_temp
        label: "Battery Temp"
        maxTemp: 70
    }

    TemperatureGauge {
        anchors.right: parent.right
        anchors.top: parent.top
        anchors.margins: 30
        temperature: inverter_temp
        label: "Inverter Temp"
        maxTemp: 70
    }

    Row{
        anchors.top: carSpeed.bottom
        anchors.left: carSpeed.left
        anchors.margins: 30
        spacing: 20

        WarningIndicator{
            active: battery_temp>40
            icon: "file:///C:/Users/marha/Documents/solar_dynamics/dashboard_qml/assets/icons/high-temperature.png"
        }

        WarningIndicator{
            active: battery_level<20
            icon: "file:///C:/Users/marha/Documents/solar_dynamics/dashboard_qml/assets/icons/low-battery_5001335.png"
        }

        WarningIndicator{
            active: brake_fault
            icon: "file:///C:/Users/marha/Documents/solar_dynamics/dashboard_qml/assets/icons/brake-system-warning.png"
        }
    }

    Row{
        anchors.top: parent.top
        anchors.left: parent.left
        anchors.margins: 40
        spacing: 20

        InteractiveButtons{
            icon: "file:///C:/Users/marha/Documents/solar_dynamics/dashboard_qml/assets/icons/3b1e5683364d94cdd17cb2c42c937c5e.png"
        }

        InteractiveButtons{
            icon: "file:///C:/Users/marha/Documents/solar_dynamics/dashboard_qml/assets/icons/horn_638456.png"
        }
    }
}


