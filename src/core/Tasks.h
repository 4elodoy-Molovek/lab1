#pragma once
#include "RungeKutta4.h"

// Задай свой номер варианта здесь
#define VARIANT_NUMBER 1

class Tasks {
public:
    // Тестовая задача
    static RHSFunction getTestEquation();
    
    // Точное решение тестовой задачи для вычисления погрешности
    static RHSFunction getTestExactSolution(double u0);

    // Основная задача: система из двух ДУ 1-го порядка
    static RHSFunction getMainEquation(double m, double c, double k, double k_star);
};