#pragma once

#include <QObject>
#include <QString>
#include <vector>
#include <QtCharts/QXYSeries>
#include "RungeKutta4.h"
#include "Tasks.h"
#include "TableModel.h"

class AppController : public QObject {
    Q_OBJECT

    // Перечисления, чтобы в QML можно было удобно выбирать тип задачи
    enum TaskType { TestTask = 0, MainTask };
    enum StepType { ConstantStep = 0, AutoStep };
    Q_ENUM(TaskType)
    Q_ENUM(StepType)

    // --- Свойства для вывода статистики в UI ---
    Q_PROPERTY(int stepCount READ stepCount NOTIFY statsChanged)
    Q_PROPERTY(double rightBoundaryDiff READ rightBoundaryDiff NOTIFY statsChanged)
    Q_PROPERTY(double maxOlp READ maxOlp NOTIFY statsChanged)
    Q_PROPERTY(int totalDoublings READ totalDoublings NOTIFY statsChanged)
    Q_PROPERTY(int totalDivisions READ totalDivisions NOTIFY statsChanged)
    
    Q_PROPERTY(double maxH READ maxH NOTIFY statsChanged)
    Q_PROPERTY(double maxHX READ maxHX NOTIFY statsChanged)
    Q_PROPERTY(double minH READ minH NOTIFY statsChanged)
    Q_PROPERTY(double minHX READ minHX NOTIFY statsChanged)
    
    Q_PROPERTY(double maxError READ maxError NOTIFY statsChanged)
    Q_PROPERTY(double maxErrorX READ maxErrorX NOTIFY statsChanged)

    Q_PROPERTY(TableModel* tableModel READ tableModel CONSTANT)

public:
    explicit AppController(QObject *parent = nullptr);

    // Главный метод, который будет вызываться из QML при нажатии на "Рассчитать"
    Q_INVOKABLE void calculate(
        int taskType, int stepType, 
        double h0, double b, double epsilon, int nMax,
        double m, double c, double k, double kStar, 
        double u0, double v0,
        QXYSeries* seriesApprox = nullptr,
        QXYSeries* seriesExact = nullptr,
        QXYSeries* seriesPhase = nullptr
    );

    // Геттеры для свойств
    int stepCount() const { return m_stepCount; }
    double rightBoundaryDiff() const { return m_rightBoundaryDiff; }
    double maxOlp() const { return m_maxOlp; }
    int totalDoublings() const { return m_totalDoublings; }
    int totalDivisions() const { return m_totalDivisions; }
    double maxH() const { return m_maxH; }
    double maxHX() const { return m_maxHX; }
    double minH() const { return m_minH; }
    double minHX() const { return m_minHX; }
    double maxError() const { return m_maxError; }
    double maxErrorX() const { return m_maxErrorX; }

    TableModel* tableModel() const { return m_tableModel; }

signals:
    // Сигнал, который говорит QML, что расчет окончен и нужно обновить текст
    void statsChanged();

    // Сигнал для масштабирования осей после расчета
    void chartRangesCalculated(
        double minX, double maxX, double minY, double maxY,
        double minPhaseX, double maxPhaseX, double minPhaseY, double maxPhaseY
    );

private:
    void calculateStatistics(const std::vector<StepRecord>& history, double b, int taskType);

    // Переменные для хранения статистики
    int m_stepCount = 0;
    double m_rightBoundaryDiff = 0.0;
    double m_maxOlp = 0.0;
    int m_totalDoublings = 0;
    int m_totalDivisions = 0;
    double m_maxH = 0.0;
    double m_maxHX = 0.0;
    double m_minH = 0.0;
    double m_minHX = 0.0;
    double m_maxError = 0.0;
    double m_maxErrorX = 0.0;

    TableModel* m_tableModel;
};