/**
 * @file Integrator.cpp
 * @brief Реализация методов численного интегрирования
 *
 * Файл содержит реализацию однопоточного и многопоточного
 * численного интегрирования функции 1 / ln(x).
 */
#include "Integrator.h"
#include <cmath>
#include <thread>
#include <vector>
#include <mutex>
#include <iostream>
 /**
  * @brief Многопоточное численное интегрирование на всём диапазоне
  *
  * Функция разбивает диапазон интегрирования на части в соответствии
  * с количеством доступных аппаратных потоков процессора.
  * Каждый поток вычисляет частичный интеграл, после чего результаты
  * суммируются с использованием мьютекса.
  *
  * @param a Нижний предел интегрирования
  * @param b Верхний предел интегрирования
  * @param h Шаг интегрирования
  * @return Приближённое значение интеграла на диапазоне [a, b]
  */
double Integrator::integrate(double a, double b, double h) {
    unsigned int threadCount = std::thread::hardware_concurrency();
    std::cout << "threads used: " << threadCount << std::endl;
    std::cout << "Number of processor cores: " << threadCount << std::endl;

    if (threadCount == 0) threadCount = 2;

    double result = 0.0;
    std::mutex resultMutex;
    std::vector<std::thread> threads;

    double range = b - a;
    double chunk = range / threadCount;

    for (unsigned int i = 0; i < threadCount; ++i) {
        double start = a + i * chunk;
        double end = (i == threadCount - 1) ? b : start + chunk;

        threads.emplace_back([&, start, end]() {
            double localSum = 0.0;

            for (double x = start; x < end; x += h) {
                localSum += (1.0 / std::log(x)) * h;
            }

            std::lock_guard<std::mutex> lock(resultMutex);
            result += localSum;
            });
    }

    for (auto& t : threads) {
        t.join();
    }

    return result;
}
/**
 * @brief Однопоточное численное интегрирование поддиапазона
 *
 * Используется для вычисления части интеграла, например,
 * на стороне клиента в распределённой системе.
 *
 * @param a Начало поддиапазона
 * @param b Конец поддиапазона
 * @param h Шаг интегрирования
 * @return Частичное значение интеграла
 */
double Integrator::integrateRange(double a, double b, double h) {
    double sum = 0.0;

    for (double x = a; x < b; x += h) {
        sum += (1.0 / std::log(x)) * h;
    }

    return sum;
}