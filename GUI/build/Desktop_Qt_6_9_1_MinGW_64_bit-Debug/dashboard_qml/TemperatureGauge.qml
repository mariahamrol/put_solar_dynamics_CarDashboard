import QtQuick
import QtQuick.Controls

Item {
    id: root
    property real temperature: 0
    property string label: "Temp"
    property real maxTemp: 100

    width: 200
    height: 320

    Canvas{
        anchors.fill: parent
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

            var temp = Math.min(Math.max(0,root.temperature),root.maxTemp)
            var pointerAngle = startAngle + (temp / root.maxTemp) * (endAngle - startAngle)
            var pointerLength = 30
            var baseWidth = 10
            var centreX = width/2
            var centreY = height - 80

            var tipX = centreX + Math.cos(pointerAngle) * outerRadius
            var tipY = centreY + Math.sin(pointerAngle) * outerRadius

            var baseRadius = outerRadius - 40

            var baseLeftX = centreX + Math.cos(pointerAngle + Math.PI / 2) * (baseWidth / 2) + Math.cos(pointerAngle) * baseRadius
            var baseLeftY = centreY + Math.sin(pointerAngle + Math.PI / 2) * (baseWidth / 2) + Math.sin(pointerAngle) * baseRadius

            var baseRightX = centreX + Math.cos(pointerAngle - Math.PI / 2) * (baseWidth / 2) + Math.cos(pointerAngle) * baseRadius
            var baseRightY = centreY  + Math.sin(pointerAngle - Math.PI / 2) * (baseWidth / 2) + Math.sin(pointerAngle) * baseRadius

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
            ctx.fillText(root.temperature.toString() + qsTr("\u2103"),centreX,centreY)

            ctx.font = "20px " + orbitronFont.name
            ctx.fillStyle = "white"
            ctx.textAlign = "center"
            ctx.fillText(root.label,centreX,centreY+30)
        }
    }
}
