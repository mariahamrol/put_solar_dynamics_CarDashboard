import QtQuick

Item {
    id: root
    property int battery: 100
    property real voltage: 12
    property real current: 450
    width: 50
    height: 200

    Rectangle{
        id: batteryBody
        color: "gray"
        radius: 8
        anchors.fill: parent

        Rectangle {
            id: batteryFill
            anchors.left: parent.left
            anchors.right: parent.right
            anchors.bottom: parent.bottom
            height: parent.height * battery / 100
            radius: 8
            gradient: Gradient {
                GradientStop { position: 0; color: battery > 20 ? "#00ff88" : "#ff4444" }
                GradientStop { position: 1; color: battery > 20 ? "#007755" : "#992222" }
                }
            Behavior on height { NumberAnimation { duration: 400; easing.type: Easing.InOutQuad } }
        }

        Text {
            anchors.centerIn: parent
            text: battery + "%"
            color: "white"
            font.pixelSize: 20
            font.family: orbitronFont.name
            font.bold: true
        }

        // Text {
        //     text: "Battery"
        //     color: "white"
        //     font.pixelSize: 18
        //     font.family: orbitronFont.name
        //     anchors.horizontalCenter: parent.horizontalCenter
        //     anchors.top: parent.bottom
        //     anchors.topMargin: 15
        // }

        Text{
            anchors.top: parent.top
            anchors.left: parent.right
            anchors.margins:  20
            text: voltage + "V" + "/" + current + "A"
            color: "white"
            font.pixelSize: 20
            font.family: orbitronFont.name
            font.bold: true
        }

        // Text{
        //     id: current_text
        //     anchors.top: voltage_text.bottom
        //     anchors.left: parent.right
        //     anchors.margins:  20
        //     text: current + "A"
        //     color: "white"
        //     font.pixelSize: 20
        //     font.family: orbitronFont.name
        //     font.bold: true
        // }
    }
}
