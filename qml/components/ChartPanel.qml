import QtQuick
import QtCharts
import QtQuick.Layouts

Item {
    id: root
    property int taskType: 0

    property alias seriesExact: seriesExact
    property alias seriesApprox: seriesApprox
    property alias seriesPhase: seriesPhase
    property alias axisX: axisX
    property alias axisY: axisY
    property alias axisXPhase: axisXPhase
    property alias axisYPhase: axisYPhase

    RowLayout {
        anchors.fill: parent
        spacing: 10

        // ==========================================
        // ГРАФИК 1: ТРАЕКТОРИИ
        // ==========================================
        Rectangle {
            Layout.fillWidth: true
            Layout.fillHeight: true
            color: "#121212" // Идеальный плоский тёмно-серый (почти чёрный) фон
            radius: 4

            ChartView {
                id: mainChart
                anchors.fill: parent
                title: root.taskType === 0 ? "Точное и приближенное решения" : "Приближенное решение u(x)"
                antialiasing: true
                
                // Оставляем белые шрифты, но убираем градиентный фон
                theme: ChartView.ChartThemeDark
                backgroundColor: "transparent"
                plotAreaColor: "transparent"

                MouseArea {
                    anchors.fill: parent
                    acceptedButtons: Qt.RightButton
                    onClicked: mainChart.zoomReset()
                    onWheel: (wheel) => {
                        if (wheel.angleDelta.y > 0) mainChart.zoom(1.2)
                        else mainChart.zoom(0.8)
                    }
                }

                ValueAxis { id: axisX; titleText: root.taskType === 0 ? "x" : "Время (c)" }
                ValueAxis { id: axisY; titleText: root.taskType === 0 ? "u" : "Смещение (см)" }

                LineSeries { id: seriesApprox; name: root.taskType === 0 ? "Приближенное (vᵢ)" : "Смещение (u)"; axisX: axisX; axisY: axisY; color: "#2196F3"; width: 2 }
                LineSeries { id: seriesExact; name: root.taskType === 0 ? "Точное (uᵢ)" : "Скорость (u')"; axisX: axisX; axisY: axisY; color: "#F44336"; width: 2 }

                Component.onCompleted: {
                        backgroundColor = "#121212"
                        plotAreaColor = "#121212"
                    }
            }
        }

        // ==========================================
        // ГРАФИК 2: ФАЗОВЫЙ ПОРТРЕТ
        // ==========================================
        Rectangle {
            Layout.fillWidth: true 
            Layout.fillHeight: true
            visible: root.taskType === 1
            color: "#121212"
            radius: 4

            ChartView {
                id: phaseChart
                anchors.fill: parent
                title: "Фазовый портрет (u' от u)"
                antialiasing: true
                
                theme: ChartView.ChartThemeDark
                backgroundColor: "transparent"
                plotAreaColor: "transparent"
                legend.visible: false
                
                MouseArea {
                    anchors.fill: parent
                    acceptedButtons: Qt.RightButton
                    onClicked: phaseChart.zoomReset()
                    onWheel: (wheel) => {
                        if (wheel.angleDelta.y > 0) phaseChart.zoom(1.2)
                        else phaseChart.zoom(0.8)
                    }
                }

                ValueAxis { id: axisXPhase; titleText: "Смещение u" }
                ValueAxis { id: axisYPhase; titleText: "Скорость u'" }

                LineSeries { id: seriesPhase; axisX: axisXPhase; axisY: axisYPhase; color: "#4CAF50"; width: 2 }

                Component.onCompleted: {
                        backgroundColor = "#121212"
                        plotAreaColor = "#121212"
                    }
                
            }
        }
    }
}