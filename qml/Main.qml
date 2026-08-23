import QtQuick
import QtQuick.Controls
import FireEffect 1.0

Window {
    id: root

    width: 800
    height: 600
    visible: true
    title: "Fire Effect"

    FireController {
        id: fire

        anchors.fill: parent
        gridWidth: 160
        gridHeight: 120
    }

    Rectangle {
        id: controlPanel

        anchors {
            bottom: parent.bottom
            horizontalCenter: parent.horizontalCenter
        }
        width: 400
        height: 80
        radius: 8
        color: "#cc111111"

        Column {
            anchors {
                top: parent.top
                left: parent.left
                right: parent.right
                margins: 8
            }
            spacing: 10

            Row {
                anchors {
                    left: parent.left
                    right: parent.right
                }
                spacing: 8

                Text {
                    anchors.verticalCenter: parent.verticalCenter
                    width: 60
                    color: "#eeeeee"
                    font.pixelSize: 12
                    text: "Intensity"
                }

                Slider {
                    id: intensitySlider

                    anchors.verticalCenter: parent.verticalCenter
                    width: parent.width - 148
                    from: 0.0
                    to: 1.0
                    value: fire.intensity
                    onMoved: fire.intensity = value
                }

                Text {
                    anchors.verticalCenter: parent.verticalCenter
                    width: 60
                    horizontalAlignment: Text.AlignRight
                    color: "#eebb44"
                    font.pixelSize: 12
                    font.bold: true
                    text: "%1 FPS".arg(fire.fps)
                }
            }

            Row {
                anchors {
                    left: parent.left
                    right: parent.right
                }
                spacing: 8

                Text {
                    anchors.verticalCenter: parent.verticalCenter
                    width: 60
                    color: "#eeeeee"
                    font.pixelSize: 12
                    text: "Cooling"
                }

                Slider {
                    id: coolingSlider

                    anchors.verticalCenter: parent.verticalCenter
                    width: parent.width - 148
                    from: 0
                    to: 5
                    stepSize: 1
                    value: fire.coolingSpeed
                    onMoved: fire.coolingSpeed = value
                }

                Text {
                    anchors.verticalCenter: parent.verticalCenter
                    width: 60
                    horizontalAlignment: Text.AlignRight
                    color: "#888888"
                    font.pixelSize: 12
                    text: fire.coolingSpeed
                }
            }
        }
    }
}
