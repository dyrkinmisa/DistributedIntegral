#pragma once

/**
 * @brief Numerical integration utilities
 */
class Integrator {
public:
    /**
     * @brief Computes integral of 1 / ln(x) on [a, b]
     * @param a Lower bound
     * @param b Upper bound
     * @param h Integration step
     * @return Integral value
     */
    static double integrate(double a, double b, double h);
    static double integrateRange(double a, double b, double h);
};