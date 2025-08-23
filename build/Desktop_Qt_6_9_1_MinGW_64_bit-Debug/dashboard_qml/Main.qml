import QtQuick
import QtQuick.Controls
import QtQuick.Shapes


ApplicationWindow{
    visible: true
    width: 1024
    height: 600
    color: "black"
    title: "PUT Solar Dynamics, Dashboard"

    property int speed: 50
    property int battery_level: 80
    property real battery_temp: 10
    property real costam_temperature: 60

    FontLoader {
        id: orbitronFont
        source: "file:///C:/Users/marha/Documents/solar_dynamics/dashboard_qml/assets/fonts/Orbitron-VariableFont_wght.ttf"
    }

    //Batery level
    Rectangle{
        id: battery
        width: 50
        height: 200
        color: "gray"
        radius: 8
        anchors{
            bottom: parent.bottom
            left: parent.left
            leftMargin: 100
            bottomMargin: 60
        }
        Rectangle {
            id: batteryFill
            anchors.left: parent.left
            anchors.right: parent.right
            anchors.bottom: parent.bottom
            height: parent.height * battery_level / 100
            radius: 8
            gradient: Gradient {
                GradientStop { position: 0; color: battery_level > 20 ? "#00ff88" : "#ff4444" }
                GradientStop { position: 1; color: battery_level > 20 ? "#007755" : "#992222" }
                }
            Behavior on height { NumberAnimation { duration: 400; easing.type: Easing.InOutQuad } }
        }

        Text {
            anchors.centerIn: parent
            text: battery_level + "%"
            color: "white"
            font.pixelSize: 20
            font.family: orbitronFont.name
            font.bold: true
        }

    }

    Text {
        text: "Battery"
        color: "white"
        font.pixelSize: 18
        font.family: orbitronFont.name
        anchors.horizontalCenter: battery.horizontalCenter
        anchors.top: battery.bottom
        anchors.topMargin: 15
    }



    Canvas {
        id: speedometer
        width: 400
        height: 400
        anchors.centerIn: parent
        onPaint: {
            var ctx = getContext("2d");
            ctx.reset()

            var centreX= width/2
            var centreY = height/2
            var radius = width/2

            var gradient = ctx.createRadialGradient(centreX, centreY, radius * 0.1, centreX, centreY, radius)
            gradient.addColorStop(0, "#021a22")
            gradient.addColorStop(1, "#032c3a")
            ctx.beginPath()
            ctx.fillStyle = gradient
            ctx.arc(centreX, centreY, radius, 0, Math.PI * 2, false)
            ctx.fill()

            ctx.beginPath();
                    ctx.arc(centreX, centreY, radius - 2, 0, Math.PI * 2);
                    ctx.strokeStyle = "#d0d0d0";
                    ctx.lineWidth = 5;
                    ctx.stroke();

            ctx.strokeStyle = "white"
            ctx.lineWidth = 2
            ctx.font = "20px " + orbitronFont.name
            ctx.textAlign = "center"
            ctx.textBaseline = "middle"
            for(var i=0;i<=200;i+=20){
                var angle = (Math.PI*0.75)+(i/200) *(Math.PI*1.5)
                var x1 = centreX + Math.cos(angle) * (radius - 10)
                var y1 = centreY + Math.sin(angle) * (radius - 10)
                var x2 = centreX + Math.cos(angle) * (radius - 30)
                var y2 = centreY + Math.sin(angle) * (radius - 30)

                ctx.beginPath()
                ctx.moveTo(x1,y1)
                ctx.lineTo(x2,y2)
                ctx.stroke()

                ctx.fillStyle="white"
                var xt = centreX + Math.cos(angle) * (radius - 50)
                var yt = centreY + Math.sin(angle) * (radius - 50)
                ctx.fillText(i.toString(),xt,yt)
            }

            ctx.font = "80px " + orbitronFont.name
            ctx.fillText(speed.toString(),centreX,centreY+110)
            ctx.font = "30px " + orbitronFont.name
            ctx.fillText("km/h",centreX,centreY+160)

            var needleAngle = (Math.PI * 0.75) + (speed / 200) * (Math.PI * 1.5)
            var needleLength = radius - 40
            var needleBaseWidth = 12

            var tipX = centreX + Math.cos(needleAngle) * needleLength
            var tipY = centreY + Math.sin(needleAngle) * needleLength

            var baseLeftX = centreX + Math.cos(needleAngle + Math.PI / 2) * (needleBaseWidth / 2)
            var baseLeftY = centreY + Math.sin(needleAngle + Math.PI / 2) * (needleBaseWidth / 2)

            var baseRightX = centreX + Math.cos(needleAngle - Math.PI / 2) * (needleBaseWidth / 2)
            var baseRightY = centreY + Math.sin(needleAngle - Math.PI / 2) * (needleBaseWidth / 2)

            ctx.beginPath()
            ctx.moveTo(tipX, tipY);
            ctx.lineTo(baseLeftX, baseLeftY)
            ctx.lineTo(baseRightX, baseRightY)
            ctx.closePath()

            ctx.fillStyle = "red"
            ctx.shadowColor = "rgba(255,0,0,0.7)"
            ctx.shadowBlur = 15
            ctx.fill()

            ctx.shadowBlur = 0
            var hubGradient = ctx.createRadialGradient(centreX, centreY, 2, centreX, centreY, 8)
            hubGradient.addColorStop(0, "#ff8080")
            hubGradient.addColorStop(1, "red")
            ctx.beginPath()
            ctx.fillStyle = hubGradient
            ctx.arc(centreX, centreY, 8, 0, Math.PI * 2, false)
            ctx.fill()
        }
    }

    Canvas{
        id: temperature_display
        width: 200
        height: 320
        anchors{
            right: parent.right
            bottom: parent.bottom
            margins: 50
        }

        onPaint: {
            var ctx = getContext("2d");
            ctx.reset()

            var outerRadius = 95
            var innerRadius = 70

            function drawArcSegment(startAngle,endAngle,color){
                ctx.beginPath()
                ctx.arc(width/2,height-80,outerRadius,startAngle,endAngle,false)
                ctx.arc(width/2,height-80,innerRadius,endAngle,startAngle,true)
                ctx.closePath()
                ctx.fillStyle = color
                ctx.fill()
            }

            var startAngle = Math.PI
            var endAngle = Math.PI*2
            var blueEnd = startAngle+Math.PI/7
            var greenEnd = startAngle + 2*Math.PI/3
            var orangeEnd = startAngle+(4*Math.PI/5)
            var redEnd = endAngle
            var tempRange = 70

            drawArcSegment(startAngle,blueEnd,"#003edb")

            drawArcSegment(blueEnd,greenEnd,"#00bd4c")

            drawArcSegment(greenEnd,orangeEnd,"#ddbd4c")

            drawArcSegment(orangeEnd,endAngle,"#af0000")

            var temp = Math.min(Math.max(0,battery_temp),tempRange)
            var pointerAngle = startAngle + (temp / tempRange) * (endAngle - startAngle)
            var pointerLength = 30
            var baseWidth = 10
            var centreX = width/2
            var centreY = height

            var tipX = centreX + Math.cos(pointerAngle) * outerRadius
            var tipY = centreY-80 + Math.sin(pointerAngle) * outerRadius

            var baseRadius = outerRadius - 40

            var baseLeftX = centreX + Math.cos(pointerAngle + Math.PI / 2) * (baseWidth / 2) + Math.cos(pointerAngle) * baseRadius
            var baseLeftY = centreY - 80 + Math.sin(pointerAngle + Math.PI / 2) * (baseWidth / 2) + Math.sin(pointerAngle) * baseRadius

            var baseRightX = centreX + Math.cos(pointerAngle - Math.PI / 2) * (baseWidth / 2) + Math.cos(pointerAngle) * baseRadius
            var baseRightY = centreY - 80 + Math.sin(pointerAngle - Math.PI / 2) * (baseWidth / 2) + Math.sin(pointerAngle) * baseRadius

            ctx.beginPath()
            ctx.fillStyle = "red"
            ctx.shadowColor = "rgba(0,0,0,0.5)"
            ctx.shadowBlur = 6


            ctx.moveTo(tipX, tipY)
            ctx.lineTo(baseLeftX, baseLeftY)
            ctx.lineTo(baseRightX, baseRightY)
            ctx.closePath()

            ctx.fill()

            ctx.font = "40px " + orbitronFont.name
            ctx.fillStyle = "white"
            ctx.textAlign = "center"
            ctx.fillText(battery_temp.toString() + qsTr("\u2103"),centreX,centreY-80)

            ctx.font = "20px " + orbitronFont.name
            ctx.fillStyle = "white"
            ctx.textAlign = "center"
            ctx.fillText("Temp 1",centreX,centreY-50)
        }
    }

    Canvas{
        id: temperature_display2
        width: 200
        height: 320
        anchors{
            right: parent.right
            top : parent.top
            margins: 50
        }

        onPaint: {
            var ctx = getContext("2d");
            ctx.reset()

            var outerRadius = 95
            var innerRadius = 70

            function drawArcSegment(startAngle,endAngle,color){
                ctx.beginPath()
                ctx.arc(width/2,height-180,outerRadius,startAngle,endAngle,false)
                ctx.arc(width/2,height-180,innerRadius,endAngle,startAngle,true)
                ctx.closePath()
                ctx.fillStyle = color
                ctx.fill()
            }

            var startAngle = Math.PI
            var endAngle = Math.PI*2
            var blueEnd = startAngle+Math.PI/7
            var greenEnd = startAngle + 2*Math.PI/3
            var orangeEnd = startAngle+(4*Math.PI/5)
            var redEnd = endAngle
            var tempRange = 70

            drawArcSegment(startAngle,blueEnd,"#003edb")

            drawArcSegment(blueEnd,greenEnd,"#00bd4c")

            drawArcSegment(greenEnd,orangeEnd,"#ddbd4c")

            drawArcSegment(orangeEnd,endAngle,"#af0000")

            var temp = Math.min(Math.max(0,costam_temperature),tempRange)
            var pointerAngle = startAngle + (temp / tempRange) * (endAngle - startAngle)
            var pointerLength = 20
            var baseWidth = 10
            var centreX = width/2
            var centreY = height -180

            var tipX = centreX + Math.cos(pointerAngle) * outerRadius
            var tipY = centreY + Math.sin(pointerAngle) * outerRadius

            var baseRadius = outerRadius - 50

            var baseLeftX = centreX + Math.cos(pointerAngle + Math.PI / 2) * (baseWidth / 2) + Math.cos(pointerAngle) * baseRadius
            var baseLeftY = centreY + Math.sin(pointerAngle + Math.PI / 2) * (baseWidth / 2) + Math.sin(pointerAngle) * baseRadius

            var baseRightX = centreX + Math.cos(pointerAngle - Math.PI / 2) * (baseWidth / 2) + Math.cos(pointerAngle) * baseRadius
            var baseRightY = centreY + Math.sin(pointerAngle - Math.PI / 2) * (baseWidth / 2) + Math.sin(pointerAngle) * baseRadius

            ctx.beginPath()
            ctx.fillStyle = "red"
            ctx.shadowColor = "rgba(0,0,0,0.5)"
            ctx.shadowBlur = 6

            ctx.moveTo(tipX, tipY)

            ctx.lineTo(baseLeftX, baseLeftY)

            ctx.lineTo(baseRightX, baseRightY)

            ctx.closePath()

            ctx.fill()

            ctx.font = "40px " + orbitronFont.name
            ctx.fillStyle = "white"
            ctx.textAlign = "center"
            ctx.fillText(costam_temperature.toString()+qsTr("\u2103"),centreX,centreY)

            ctx.font = "20px " + orbitronFont.name
            ctx.fillStyle = "white"
            ctx.textAlign = "center"
            ctx.fillText("Temp 2",centreX,centreY+30)
        }
    }

    Rectangle{
        width: 50
        height:50
        color:"gray"
        anchors{
            top: parent.top
            left: parent.left
            margins: 50
        }

        Image{
            id: iconLights
            source: "file:///C:/Users/marha/Documents/solar_dynamics/dashboard_qml/assets/icons/3b1e5683364d94cdd17cb2c42c937c5e.png"
            width: 40
            height: 40
            anchors.centerIn: parent
            fillMode: Image.PreserveAspectFit
        }
    }
}
