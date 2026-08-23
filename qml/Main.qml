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
            top: parent.top
            left: parent.left
            margins: 8
        }
        width: Math.min(420, root.width * 0.52)
        height: column.implicitHeight + 16
        radius: 8
        color: "#cc111111"

        Column {
            id: column

            anchors {
                top: parent.top
                left: parent.left
                right: parent.right
                margins: 8
            }
            spacing: fontMetrics.font.pixelSize * 0.8

            FontMetrics {
                id: fontMetrics
                font.pixelSize: Math.max(11, Math.min(16, controlPanel.width / 30))
            }

            FontMetrics {
                id: boldMetrics
                font.pixelSize: Math.max(11, Math.min(16, controlPanel.width / 30))
                font.bold: true
            }

            Row {
                anchors {
                    left: parent.left
                    right: parent.right
                }
                spacing: 8

                Text {
                    anchors.verticalCenter: parent.verticalCenter
                    width: controlPanel.width * 0.18
                    color: "#eebb44"
                    font: boldMetrics.font
                    text: "FPS"
                }

                Item {
                    width: parent.width - controlPanel.width * 0.18 - 60 - 16
                    height: 1
                }

                Text {
                    anchors.verticalCenter: parent.verticalCenter
                    width: 60
                    horizontalAlignment: Text.AlignRight
                    color: "#eebb44"
                    font: boldMetrics.font
                    text: fire.fps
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
                    width: controlPanel.width * 0.18
                    color: "#eeeeee"
                    font: fontMetrics.font
                    text: "Intensity"
                }

                Slider {
                    id: intensitySlider

                    anchors.verticalCenter: parent.verticalCenter
                    width: parent.width - controlPanel.width * 0.18 - 60 - 16
                    from: 0.0
                    to: 1.0
                    value: fire.intensity
                    onMoved: fire.intensity = value
                }

                Text {
                    anchors.verticalCenter: parent.verticalCenter
                    width: 60
                    horizontalAlignment: Text.AlignRight
                    color: "#eeeeee"
                    font: fontMetrics.font
                    text: "%1".arg(fire.intensity.toFixed(2))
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
                    width: controlPanel.width * 0.18
                    color: "#eeeeee"
                    font: fontMetrics.font
                    text: "Cooling"
                }

                Slider {
                    id: coolingSlider

                    anchors.verticalCenter: parent.verticalCenter
                    width: parent.width - controlPanel.width * 0.18 - 60 - 16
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
                    font: fontMetrics.font
                    text: fire.coolingSpeed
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
                    width: controlPanel.width * 0.18
                    color: "#eeeeee"
                    font: fontMetrics.font
                    text: "Wind"
                }

                Slider {
                    id: windSlider

                    anchors.verticalCenter: parent.verticalCenter
                    width: parent.width - controlPanel.width * 0.18 - 60 - 16
                    from: -5
                    to: 5
                    stepSize: 1
                    value: fire.wind
                    onMoved: fire.wind = value
                }

                Text {
                    anchors.verticalCenter: parent.verticalCenter
                    width: 60
                    horizontalAlignment: Text.AlignRight
                    color: "#88ccff"
                    font: fontMetrics.font
                    text: fire.wind
                }
            }
        }
    }
}