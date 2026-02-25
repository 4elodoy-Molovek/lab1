#pragma once

#include <vector>
#include <functional>

// Псевдоним для вектора состояния (размер 1 для тестовой задачи, 2 для основной)
using State = std::vector<double>;

// Псевдоним для правой части системы ДУ: f(x, y)
using RHSFunction = std::function<State(double, const State&)>;

// Структура для хранения данных одного шага (соответствует столбцам из таблиц)
struct StepRecord {
    int i;                  // Номер шага 
    double xi;              // Точка на оси x 
    State vi;               // Точка приближенной траектории с текущим шагом 
    State v2i;              // Точка приближенной траектории с половинным шагом 
    State vi_minus_v2i;     // Разность vi и v2i 
    double OLP;             // Оценка локальной погрешности на шаге 
    double hi;              // Текущий шаг 
    int C1;                 // Счетчик деления шага 
    int C2;                 // Счетчик удвоений шага 
    
    // Поля для тестовой задачи
    State ui;               // Точка точной траектории 
    double abs_ui_minus_vi; // |ui - vi| [cite: 30]
};

class RungeKutta4 {
public:
    // Базовый шаг метода Рунге-Кутта 4-го порядка
    static State makeStep(double x, const State& y, double h, const RHSFunction& f);

    // Режим 1: Решение без контроля локальной погрешности (с постоянным шагом)
    static std::vector<StepRecord> solveConstantStep(
        const RHSFunction& f,
        double x0, const State& y0,
        double h, double b, int nMax,
        const RHSFunction& exactSolution = nullptr);

    // Режим 2: Решение с контролем локальной погрешности
    static std::vector<StepRecord> solveWithControl(
        const RHSFunction& f,
        double x0, const State& y0,
        double h0, double b, double epsilon, int nMax,
        const RHSFunction& exactSolution = nullptr);

private:
    // Вспомогательные функции для векторной арифметики
    static State add(const State& a, const State& b);
    static State multiply(const State& a, double scalar);
    static double norm(const State& a); 
};