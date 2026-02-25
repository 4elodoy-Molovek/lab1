import QtQuick
import QtQuick.Controls.Material
import QtQuick.Layouts
import Chislaki.App 1.0
import "components"

ApplicationWindow {
    visible: true
    width: 1200
    height: 800
    title: "Задача Коши"

    Material.theme: Material.Dark
    Material.accent: Material.Blue
    Material.primary: Material.BlueGrey

    AppController {
        id: backend
        
        // Ловим сигнал и меняем оси
        onChartRangesCalculated: (minX, maxX, minY, maxY, minPhaseX, maxPhaseX, minPhaseY, maxPhaseY) => {
            chartPanel.axisX.min = minX;             chartPanel.axisX.max = maxX
            chartPanel.axisY.min = minY;             chartPanel.axisY.max = maxY
            chartPanel.axisXPhase.min = minPhaseX;   chartPanel.axisXPhase.max = maxPhaseX
            chartPanel.axisYPhase.min = minPhaseY;   chartPanel.axisYPhase.max = maxPhaseY
        }
    }

    RowLayout {
        anchors.fill: parent
        spacing: 0

        InputPanel {
            id: inputPanel
            Layout.fillHeight: true
            Layout.preferredWidth: 350
            
            onCalculateRequested: (taskType, stepType, h0, b, eps, nMax, m, c, k, kStar, u0, v0) => {
                // Передаем графики в C++ последними тремя аргументами
                backend.calculate(taskType, stepType, h0, b, eps, nMax, m, c, k, kStar, u0, v0,
                                  chartPanel.seriesApprox, chartPanel.seriesExact, chartPanel.seriesPhase);
            }
        }

        ColumnLayout {
            Layout.fillWidth: true
            Layout.fillHeight: true
            spacing: 0

            TabBar {
                id: tabBar
                Layout.fillWidth: true
                TabButton { text: "Таблица данных" }
                TabButton { text: "Графики" }
            }

            StackLayout {
                Layout.fillWidth: true
                Layout.fillHeight: true
                currentIndex: tabBar.currentIndex

                // Вкладка 1: Таблица
                Item {
                    ColumnLayout {
                        anchors.fill: parent; anchors.margins: 10
                        HorizontalHeaderView { id: horizontalHeader; syncView: tableView; Layout.fillWidth: true }
                        TableView {
                            id: tableView
                            Layout.fillWidth: true
                            Layout.fillHeight: true
                            columnSpacing: 1
                            rowSpacing: 1
                            clip: true

                            model: backend.tableModel

                            columnWidthProvider: function(column) {
                                if (column === 1) return 150;
                                if (column >= 2 && column <= 5) return 160;
                                if (column >= 9) return 160;
                                return 70;
                            }

                            delegate: Rectangle {
                                implicitHeight: 35
                                color: "#303030"
                                border.color: "#424242"
                                border.width: 1

                                Text {
                                    anchors.centerIn: parent
                                    text: display !== undefined ? display : ""
                                    color: "white"
                                    font.pointSize: 10
                                }
                            }
                        }
                    }
                }

                ChartPanel {
                    id: chartPanel
                    taskType: inputPanel.currentTaskType
                }
            }

            // Статистика
            Pane {
                Layout.fillWidth: true; Material.elevation: 4; Material.background: "#212121"
                GridLayout {
                    anchors.fill: parent; columns: 3; rowSpacing: 5; columnSpacing: 20
                    Label { text: "Шагов (n): <b>" + backend.stepCount + "</b>" }
                    Label { text: "b - xₙ: <b>" + backend.rightBoundaryDiff.toExponential(4) + "</b>" }
                    Label { text: "max |ОЛП|: <b>" + backend.maxOlp.toExponential(4) + "</b>" }

                    Label { text: "Удвоений шага: <b>" + backend.totalDoublings + "</b>" }
                    Label { text: "Делений шага: <b>" + backend.totalDivisions + "</b>" }
                    Label { text: "max hᵢ: <b>" + backend.maxH.toPrecision(4) + "</b> при x = " + backend.maxHX.toPrecision(4) }

                    Label { text: "min hᵢ: <b>" + backend.minH.toPrecision(4) + "</b> при x = " + backend.minHX.toPrecision(4) }
                    Label { 
                        text: "max |uᵢ - vᵢ|: <b>" + backend.maxError.toExponential(4) + "</b> при x = " + backend.maxErrorX.toPrecision(4)
                        visible: taskTypeCombo.currentIndex === 0 
                    }
                }
            }
        }
    }
}