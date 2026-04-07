import QtQuick 2.15
import QtQuick.Controls 2.15

Item {
    id: root
    property int speed: 0
    property int maxSpeed: 90
    width: 400
    height: 400
    
    // Płynna animacja prędkości
    property real animatedSpeed: 0
    
    Behavior on animatedSpeed {
        NumberAnimation {
            duration: 300
            easing.type: Easing.OutCubic
        }
    }
    
    onSpeedChanged: {
        animatedSpeed = speed
        speedometer.requestPaint()
    }

    Canvas {
        id: speedometer
        anchors.fill: parent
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
                var angle = (Math.PI*0.75)+(i/root.maxSpeed) *(Math.PI*1.5)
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
            ctx.fillText(root.speed.toString(),centreX,centreY+110)
            ctx.font = "30px " + orbitronFont.name
            ctx.fillText("km/h",centreX,centreY+160)

            var needleAngle = (Math.PI * 0.75) + (root.animatedSpeed / root.maxSpeed) * (Math.PI * 1.5)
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
}
