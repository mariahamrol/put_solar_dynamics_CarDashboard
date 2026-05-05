import QtQuick 2.15

Item {
    id: root
    property int battery: 100
    property real voltage: 12
    property real current: 450
    width: 400
    height: 50

    Rectangle{
        id: batteryBody
        color: "gray"
        radius: 8
        anchors.fill: parent

        Rectangle {
            id: batteryFill
            anchors.left: parent.left
            anchors.bottom: parent.bottom
            height: parent.height
            width: parent.width * battery / 100
            radius: 8
            gradient: Gradient {
                GradientStop { position: 0; color: battery > 20 ? "#00ff88" : "#ff4444" }
                GradientStop { position: 1; color: battery > 20 ? "#007755" : "#992222" }
                }
            Behavior on width { NumberAnimation { duration: 400; easing.type: Easing.InOutQuad } }
        }

        Text {
            anchors.centerIn: parent
            text: battery + "%"
            color: "black"
            font.pixelSize: 20
            font.family: orbitronFont.name
            font.bold: true
        }
    }
}
