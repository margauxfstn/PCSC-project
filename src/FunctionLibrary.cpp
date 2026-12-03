/**
 * @file FunctionLibrary.cpp
 * @brief Definition of the available functions.
 *
 * To add a function: add an "if" here, and nothing else.
 */
#include "FunctionLibrary.hpp"

#include <cmath>

#include "Exceptions.hpp"

std::unique_ptr<Function> makeFunction(const std::string &name) {
    // --- scalar functions (f then, if known, f') ---------------------------
    if (name == "x2_minus_2") { // root: sqrt(2)
        return makeScalarFunction([](double x) { return x * x - 2.0; },
                                  [](double x) { return 2.0 * x; });
    }
    if (name == "x2_minus_2_no_derivative") {
        return makeScalarFunction([](double x) { return x * x - 2.0; });
    }
    if (name == "x_minus_cos") { // root: about 0.739085
        return makeScalarFunction([](double x) { return x - std::cos(x); },
                                  [](double x) { return 1.0 + std::sin(x); });
    }
    if (name == "cubic") { // root: about 1.521380
        return makeScalarFunction([](double x) { return x * x * x - x - 2.0; },
                                  [](double x) { return 3.0 * x * x - 1.0; });
    }
    if (name == "double_root") { // double root at 1: Newton slows down
        return makeScalarFunction([](double x) { return (x - 1.0) * (x - 1.0); },
                                  [](double x) { return 2.0 * (x - 1.0); });
    }

    // --- iteration functions phi for the fixed-point method ----------------
    if (name == "cos") {
        return makeScalarFunction([](double x) { return std::cos(x); });
    }
    if (name == "cubic_phi") { // x = cube root of (x + 2)
        return makeScalarFunction([](double x) { return std::cbrt(x + 2.0); });
    }

    // --- system of 2 equations in 2 unknowns -------------------------------
    if (name == "circle_line") { // x^2 + y^2 = 4 and x = y
        auto value = [](const Vector &v) -> Vector {
            Vector result(2);
            result << v(0) * v(0) + v(1) * v(1) - 4.0, v(0) - v(1);
            return result;
        };
        auto jacobian = [](const Vector &v) -> Matrix {
            Matrix result(2, 2);
            result << 2.0 * v(0), 2.0 * v(1), // row 1
                1.0, -1.0;                    // row 2
            return result;
        };
        return std::make_unique<LambdaFunction>(2, 2, value, jacobian);
    }

    throw InputError("unknown function: " + name);
}
