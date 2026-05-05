import QtQuick 2.15

Item {
    id: root
    property bool active: false
    property string icon: ""
    property color activeColor: "#00bd4c"
    property color inactiveColor: "grey"

    width: 50
    height:50

    Rectangle{
        id: waringidicator
        width:50
        height:50
        radius:8
        color: root.active ? root.activeColor : root.inactiveColor
        border.color: "grey"
        Image{
            anchors.fill: parent
            anchors.margins: 5
            source: root.icon
            fillMode: Image.PreserveAspectFit
            opacity: root.active ? 1.0 : 0.3
        }

        MouseArea{
            anchors.fill: parent
            onClicked: { root.active = !root.active}
        }
    }
}
