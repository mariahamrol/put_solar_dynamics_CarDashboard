import QtQuick 2.15

Item {
    id: root
    property bool active: false
    property string icon: ""

    width: 50
    height:50

    Rectangle{
        id: waringidicator
        width:50
        height:50
        radius:8
        color: active ? "red" : "transparent"
        border.color: "red"
        visible: active
        Image{
            anchors.fill: parent
            anchors.margins: 5
            source: root.icon
            fillMode: Image.PreserveAspectFit
        }
    }
    SequentialAnimation on opacity {
        id: blinkAnim
        loops: Animation.Infinite
        running: root.active

        NumberAnimation { from: 1.0; to: 0.3; duration: 400 }
        NumberAnimation { from: 0.3; to: 1.0; duration: 400 }
    }
}
