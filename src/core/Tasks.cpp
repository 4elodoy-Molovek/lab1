#include "Tasks.h"
#include <cmath>

// --- Тестовая задача ---

RHSFunction Tasks::getTestEquation() {
    // Вычисляем коэффициент перед u: (-1)^N * (N / 2)
    double coeff = std::pow(-1.0, VARIANT_NUMBER) * (VARIANT_NUMBER / 2.0);
    
    return [coeff](double /*x*/, const State& y) -> State {
        return {coeff * y[0]};
    };
}

RHSFunction Tasks::getTestExactSolution(double u0) {
    double coeff = std::pow(-1.0, VARIANT_NUMBER) * (VARIANT_NUMBER / 2.0);
    
    return [coeff, u0](double x, const State& /*y*/) -> State {
        return {u0 * std::exp(coeff * x)};
    };
}

// --- Основная задача ---

RHSFunction Tasks::getMainEquation(double m, double c, double k, double k_star) {
    return [m, c, k, k_star](double /*x*/, const State& y) -> State {
        double u = y[0];
        double v = y[1];
        
        double du_dx = v;
        double dv_dx = -(c * v + k * u + k_star * std::pow(u, 3)) / m;
        
        return {du_dx, dv_dx};
    };
}