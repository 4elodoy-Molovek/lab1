import QtQuick
import QtQuick.Controls.Material
import QtQuick.Layouts

Pane {
    id: root
    Material.elevation: 4

    // Экспортируем данные наружу
    property int currentTaskType: taskTypeCombo.currentIndex
    
    // Сигнал, который передаст все введенные параметры в main.qml
    signal calculateRequested(int taskType, int stepType, real h0, real b, real eps, int nMax, real m, real c, real k, real kStar, real u0, real v0)

    ScrollView {
        anchors.fill: parent
        clip: true

        ColumnLayout {
            width: parent.width - 20
            spacing: 15

            Label { text: "Настройки задачи"; font.bold: true; font.pointSize: 12 }
            
            ComboBox { id: taskTypeCombo; Layout.fillWidth: true; model: ["Тестовая задача", "Основная задача"] }
            ComboBox { id: stepTypeCombo; Layout.fillWidth: true; model: ["Постоянный шаг", "С контролем погрешности (ОЛП)"] }

            Rectangle { Layout.fillWidth: true; height: 1; color: "#424242"; Layout.topMargin: 10; Layout.bottomMargin: 10 }

            Label { text: "Параметры интегратора"; font.bold: true; font.pointSize: 12 }
            
            RowLayout {
                TextField { id: h0Input; Layout.fillWidth: true; placeholderText: "h₀"; text: "0.01" }
                TextField { id: bInput; Layout.fillWidth: true; placeholderText: "Граница b"; text: "1.0" }
            }
            
            RowLayout {
                TextField { id: epsInput; Layout.fillWidth: true; placeholderText: "ε (ОЛП)"; text: "0.001"; enabled: stepTypeCombo.currentIndex === 1 }
                TextField { id: nMaxInput; Layout.fillWidth: true; placeholderText: "N max"; text: "10000" }
            }

            Rectangle { Layout.fillWidth: true; height: 1; color: "#424242"; Layout.topMargin: 10; Layout.bottomMargin: 10 }

            Label { text: "Начальные условия и система"; font.bold: true; font.pointSize: 12 }
            
            RowLayout {
                TextField { id: u0Input; Layout.fillWidth: true; placeholderText: "u₀"; text: "10" }
                TextField { id: v0Input; Layout.fillWidth: true; placeholderText: "u'₀"; text: "0"; enabled: taskTypeCombo.currentIndex === 1 }
            }

            RowLayout {
                enabled: taskTypeCombo.currentIndex === 1
                TextField { id: mInput; Layout.fillWidth: true; placeholderText: "m"; text: "0.01" }
                TextField { id: cInput; Layout.fillWidth: true; placeholderText: "c"; text: "0.15" }
            }

            RowLayout {
                enabled: taskTypeCombo.currentIndex === 1
                TextField { id: kInput; Layout.fillWidth: true; placeholderText: "k"; text: "2.0" }
                TextField { id: kStarInput; Layout.fillWidth: true; placeholderText: "k*"; text: "2.0" }
            }

            Button {
                Layout.fillWidth: true
                Layout.topMargin: 10
                text: "РАССЧИТАТЬ"
                highlighted: true
                onClicked: {
                    root.calculateRequested(
                        taskTypeCombo.currentIndex, stepTypeCombo.currentIndex,
                        parseFloat(h0Input.text), parseFloat(bInput.text), parseFloat(epsInput.text), parseInt(nMaxInput.text),
                        parseFloat(mInput.text), parseFloat(cInput.text), parseFloat(kInput.text), parseFloat(kStarInput.text),
                        parseFloat(u0Input.text), parseFloat(v0Input.text)
                    )
                }
            }
        }
    }
}