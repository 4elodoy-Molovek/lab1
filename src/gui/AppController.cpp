#include "AppController.h"
#include <cmath>
#include <algorithm>
#include <limits>

AppController::AppController(QObject *parent) : QObject(parent) {
    m_tableModel = new TableModel(this);
}

void AppController::calculate(
    int taskType, int stepType, 
    double h0, double b, double epsilon, int nMax,
    double m, double c, double k, double kStar, 
    double u0, double v0,
    QXYSeries* seriesApprox,
    QXYSeries* seriesExact,
    QXYSeries* seriesPhase) 
{
    std::vector<StepRecord> history;

    if (taskType == TestTask) {
        State y0 = {u0};
        auto eq = Tasks::getTestEquation();
        auto exact = Tasks::getTestExactSolution(u0);

        if (stepType == ConstantStep) {
            history = RungeKutta4::solveConstantStep(eq, 0.0, y0, h0, b, nMax, exact);
        } else {
            history = RungeKutta4::solveWithControl(eq, 0.0, y0, h0, b, epsilon, nMax, exact);
        }
    } else { // MainTask
        State y0 = {u0, v0};
        auto eq = Tasks::getMainEquation(m, c, k, kStar);
        
        // Для основной задачи точное решение нам неизвестно, передаем nullptr
        if (stepType == ConstantStep) {
            history = RungeKutta4::solveConstantStep(eq, 0.0, y0, h0, b, nMax, nullptr);
        } else {
            history = RungeKutta4::solveWithControl(eq, 0.0, y0, h0, b, epsilon, nMax, nullptr);
        }
    }

    // Передаем данные в модель таблицы для отрисовки (пока закомментировано)
    m_tableModel->setRecords(history, taskType == TestTask);

    // Считаем статистику для вывода под таблицей
    calculateStatistics(history, b, taskType);

    // ==========================================
    // ПОДГОТОВКА ДАННЫХ ДЛЯ ГРАФИКОВ
    // ==========================================
    QList<QPointF> pointsApprox;
    QList<QPointF> pointsExact;
    QList<QPointF> pointsPhase;

    // Переменные для поиска минимумов и максимумов (чтобы отмасштабировать оси)
    double minY = u0, maxY = u0;
    double minPhaseX = u0, maxPhaseX = u0;
    double minPhaseY = v0, maxPhaseY = v0;

    for (const auto& rec : history) {
        // Главный график: x и u (смещение)
        pointsApprox.append(QPointF(rec.xi, rec.vi[0]));
        minY = std::min(minY, rec.vi[0]);
        maxY = std::max(maxY, rec.vi[0]);

        if (taskType == TestTask) {
            // Тестовая задача: рисуем точное решение
            pointsExact.append(QPointF(rec.xi, rec.ui[0]));
            minY = std::min(minY, rec.ui[0]);
            maxY = std::max(maxY, rec.ui[0]);
        } else {
            // Основная задача: рисуем скорость (v) на втором графике
            pointsExact.append(QPointF(rec.xi, rec.vi[1])); 
            minY = std::min(minY, rec.vi[1]);
            maxY = std::max(maxY, rec.vi[1]);

            // Фазовый портрет: зависимость скорости от смещения
            pointsPhase.append(QPointF(rec.vi[0], rec.vi[1]));
            minPhaseX = std::min(minPhaseX, rec.vi[0]);
            maxPhaseX = std::max(maxPhaseX, rec.vi[0]);
            minPhaseY = std::min(minPhaseY, rec.vi[1]);
            maxPhaseY = std::max(maxPhaseY, rec.vi[1]);
        }
    }

    // Быстрая замена точек в графиках
    if (seriesApprox) seriesApprox->replace(pointsApprox);
    if (seriesExact) seriesExact->replace(pointsExact);
    if (seriesPhase) seriesPhase->replace(pointsPhase);

    // Добавляем отступы (10%), чтобы график не прилипал к краям осей
    double marginY = (maxY - minY) * 0.1; if (marginY == 0) marginY = 1.0;
    double mPx = (maxPhaseX - minPhaseX) * 0.1; if (mPx == 0) mPx = 1.0;
    double mPy = (maxPhaseY - minPhaseY) * 0.1; if (mPy == 0) mPy = 1.0;

    // Отправляем сигнал интерфейсу, чтобы он раздвинул оси
    emit chartRangesCalculated(
        0, b, minY - marginY, maxY + marginY,
        minPhaseX - mPx, maxPhaseX + mPx, minPhaseY - mPy, maxPhaseY + mPy
    );
}

void AppController::calculateStatistics(const std::vector<StepRecord>& history, double b, int taskType) {
    if (history.empty()) return;

    m_stepCount = history.back().i;
    m_rightBoundaryDiff = std::abs(b - history.back().xi);
    
    m_maxOlp = 0.0;
    m_totalDoublings = 0;
    m_totalDivisions = 0;
    
    m_maxH = 0.0;
    m_maxHX = 0.0;
    m_minH = std::numeric_limits<double>::max();
    m_minHX = 0.0;
    
    m_maxError = 0.0;
    m_maxErrorX = 0.0;

    for (const auto& rec : history) {
        if (rec.OLP > m_maxOlp) m_maxOlp = rec.OLP;
        
        m_totalDoublings += rec.C2;
        m_totalDivisions += rec.C1;

        if (rec.hi > m_maxH) {
            m_maxH = rec.hi;
            m_maxHX = rec.xi - rec.hi; // Шаг применялся из предыдущей точки
        }
        if (rec.hi < m_minH) {
            m_minH = rec.hi;
            m_minHX = rec.xi - rec.hi;
        }

        if (taskType == TestTask && rec.abs_ui_minus_vi > m_maxError) {
            m_maxError = rec.abs_ui_minus_vi;
            m_maxErrorX = rec.xi;
        }
    }

    // Сообщаем QML, что данные обновились
    emit statsChanged();
}