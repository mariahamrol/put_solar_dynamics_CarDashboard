import QtQuick 2.15
import QtQuick.Controls 2.15

Item {
    id: root
    property real temperature: 0
    property real voltage: 12
    property real current: 450
    property string label: "Temp"
    property real maxTemp: 100

    width: 200
    height: 60

    Rectangle {
        id: background
        anchors.fill: parent
        radius: 8
        color: "transparent"
        border.color: "white"
        border.width: 1


        Column {
            anchors.centerIn: parent
            spacing: 6

            Text {
                text: root.label
                color: "white"
                font.pixelSize: 15
                font.family: orbitronFont.name
                font.bold: true
                anchors.horizontalCenter: parent.horizontalCenter
            }

            // Text {
            //     text: root.temperature.toFixed(1) + qsTr("\u2103")
            //     color: "white"
            //     font.pixelSize: 20
            //     font.family: orbitronFont.name
            //     anchors.horizontalCenter: parent.horizontalCenter
            //     SequentialAnimation on opacity {
            //         running: root.temperature > root.maxTemp * 0.85
            //         loops: Animation.Infinite
            //         PropertyAnimation { to: 0.3; duration: 300 }
            //         PropertyAnimation { to: 1.0; duration: 300 }
            //     }
            // }

            Text{
                text: voltage.toFixed(1) + "V" + " / " + current.toFixed(1) + "A"
                color: "white"
                font.pixelSize: 20
                font.family: orbitronFont.name
                anchors.horizontalCenter: parent.horizontalCenter
            }
        }

        // blinking if overheated
        // SequentialAnimation on opacity {
        //     running: root.temperature > root.maxTemp * 0.85
        //     loops: Animation.Infinite
        //     PropertyAnimation { to: 0.3; duration: 300 }
        //     PropertyAnimation { to: 1.0; duration: 300 }
        // }
    }
}
