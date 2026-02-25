#include "RungeKutta4.h"
#include <cmath>
#include <algorithm>

// --- Вспомогательные математические функции ---

State RungeKutta4::add(const State& a, const State& b) {
    State res(a.size());
    for (size_t i = 0; i < a.size(); ++i) {
        res[i] = a[i] + b[i];
    }
    return res;
}

State RungeKutta4::multiply(const State& a, double scalar) {
    State res(a.size());
    for (size_t i = 0; i < a.size(); ++i) {
        res[i] = a[i] * scalar;
    }
    return res;
}

double RungeKutta4::norm(const State& a) {
    double max_val = 0.0;
    for (double val : a) {
        max_val = std::max(max_val, std::abs(val));
    }
    return max_val;
}

// --- Основной шаг метода Рунге-Кутта ---

State RungeKutta4::makeStep(double x, const State& y, double h, const RHSFunction& f) {
    State k1 = f(x, y);
    State k2 = f(x + h / 2.0, add(y, multiply(k1, h / 2.0)));
    State k3 = f(x + h / 2.0, add(y, multiply(k2, h / 2.0)));
    State k4 = f(x + h, add(y, multiply(k3, h)));

    State res = y;
    for (size_t j = 0; j < y.size(); ++j) {
        res[j] += (h / 6.0) * (k1[j] + 2.0 * k2[j] + 2.0 * k3[j] + k4[j]);
    }
    return res;
}

// --- Режим 1: Решение с постоянным шагом ---

std::vector<StepRecord> RungeKutta4::solveConstantStep(
    const RHSFunction& f, double x0, const State& y0,
    double h, double b, int nMax, const RHSFunction& exactSolution) 
{
    std::vector<StepRecord> history;
    double x = x0;
    State y = y0;
    int i = 0;

    // Контроль числа итераций Nmax и выхода на правую границу b [cite: 24]
    while (x < b && i < nMax) {
        // Корректировка последнего шага, чтобы не перешагнуть границу b
        if (x + h > b) {
            h = b - x;
        }

        State vi = makeStep(x, y, h, f);
        
        // Вычисление с половинным шагом для оценки ОЛП 
        State v2i_half = makeStep(x, y, h / 2.0, f);
        State v2i = makeStep(x + h / 2.0, v2i_half, h / 2.0, f);
        
        State diff(y.size());
        for (size_t j = 0; j < y.size(); ++j) diff[j] = vi[j] - v2i[j];
        
        double olp = norm(diff) / 15.0; // Для метода 4-го порядка

        StepRecord record;
        record.i = i + 1;
        record.xi = x + h;
        record.vi = vi;
        record.v2i = v2i;
        record.vi_minus_v2i = diff;
        record.OLP = olp;
        record.hi = h;
        record.C1 = 0;
        record.C2 = 0;

        if (exactSolution) {
            record.ui = exactSolution(record.xi, State{}); // Точное решение
            State err(y.size());
            for (size_t j = 0; j < y.size(); ++j) err[j] = record.ui[j] - vi[j];
            record.abs_ui_minus_vi = norm(err);
        }

        history.push_back(record);
        
        x += h;
        y = vi; 
        i++;
        
        // Защита от зацикливания из-за ошибок округления
        if (std::abs(x - b) < 1e-12) break; 
    }
    return history;
}

// --- Режим 2: Решение с автоматическим выбором шага ---

std::vector<StepRecord> RungeKutta4::solveWithControl(
    const RHSFunction& f, double x0, const State& y0,
    double h0, double b, double epsilon, int nMax, const RHSFunction& exactSolution) 
{
    std::vector<StepRecord> history;
    double x = x0;
    State y = y0;
    double h = h0;
    int i = 0;
    
    int c1_total = 0; // Счетчик делений на текущем шаге
    int c2_total = 0; // Счетчик удвоений на текущем шаге

    // Контроль числа итераций Nmax и выхода на правую границу b [cite: 24]
    while (x < b && i < nMax) {
        if (x + h > b) {
            h = b - x;
        }

        State vi = makeStep(x, y, h, f);
        State v2i_half = makeStep(x, y, h / 2.0, f);
        State v2i = makeStep(x + h / 2.0, v2i_half, h / 2.0, f);
        
        State diff(y.size());
        for (size_t j = 0; j < y.size(); ++j) diff[j] = vi[j] - v2i[j];
        
        double olp = norm(diff) / 15.0;

        // Проверка погрешности [cite: 23]
        if (olp > epsilon) {
            h /= 2.0;       // Шаг не принят, дробим
            c1_total++;
            continue;       // Пересчитываем шаг
        }

        // Шаг принят, записываем в историю
        StepRecord record;
        record.i = i + 1;
        record.xi = x + h;
        record.vi = vi;
        record.v2i = v2i;
        record.vi_minus_v2i = diff;
        record.OLP = olp;
        record.hi = h;
        record.C1 = c1_total;
        record.C2 = c2_total;

        if (exactSolution) {
            record.ui = exactSolution(record.xi, State{});
            State err(y.size());
            for (size_t j = 0; j < y.size(); ++j) err[j] = record.ui[j] - vi[j];
            record.abs_ui_minus_vi = norm(err);
        }

        history.push_back(record);
        
        x += h;
        y = vi; 
        i++;
        
        c1_total = 0;
        c2_total = 0;

        // Если точность с большим запасом, удваиваем шаг для следующей итерации
        if (olp < epsilon / 32.0) {
            h *= 2.0;
            c2_total++;
        }
        
        if (std::abs(x - b) < 1e-12) break;
    }
    return history;
}