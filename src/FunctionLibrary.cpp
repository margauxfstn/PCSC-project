/**
 * @file FunctionLibrary.cpp
 * @brief Définition des fonctions disponibles.
 *
 * Pour ajouter une fonction : ajouter un "if" ici, et rien d'autre.
 */
#include "FunctionLibrary.hpp"

#include <cmath>

#include "Exceptions.hpp"

std::unique_ptr<Function> makeFunction(const std::string &name) {
    // --- fonctions scalaires (f puis, si on la connaît, f') ---------------
    if (name == "x2_minus_2") { // racine : sqrt(2)
        return makeScalarFunction([](double x) { return x * x - 2.0; },
                                  [](double x) { return 2.0 * x; });
    }
    if (name == "x2_minus_2_no_derivative") {
        return makeScalarFunction([](double x) { return x * x - 2.0; });
    }
    if (name == "x_minus_cos") { // racine : environ 0.739085
        return makeScalarFunction([](double x) { return x - std::cos(x); },
                                  [](double x) { return 1.0 + std::sin(x); });
    }
    if (name == "cubic") { // racine : environ 1.521380
        return makeScalarFunction([](double x) { return x * x * x - x - 2.0; },
                                  [](double x) { return 3.0 * x * x - 1.0; });
    }
    if (name == "double_root") { // racine double en 1 : Newton ralentit
        return makeScalarFunction([](double x) { return (x - 1.0) * (x - 1.0); },
                                  [](double x) { return 2.0 * (x - 1.0); });
    }

    // --- fonctions d'itération phi pour le point fixe ---------------------
    if (name == "cos") {
        return makeScalarFunction([](double x) { return std::cos(x); });
    }
    if (name == "cubic_phi") { // x = racine cubique de (x + 2)
        return makeScalarFunction([](double x) { return std::cbrt(x + 2.0); });
    }

    // --- système de 2 équations à 2 inconnues -----------------------------
    if (name == "circle_line") { // x^2 + y^2 = 4 et x = y
        auto value = [](const Vector &v) -> Vector {
            Vector result(2);
            result << v(0) * v(0) + v(1) * v(1) - 4.0, v(0) - v(1);
            return result;
        };
        auto jacobian = [](const Vector &v) -> Matrix {
            Matrix result(2, 2);
            result << 2.0 * v(0), 2.0 * v(1), // ligne 1
                1.0, -1.0;                    // ligne 2
            return result;
        };
        return std::make_unique<LambdaFunction>(2, 2, value, jacobian);
    }

    throw InputError("unknown function: " + name);
}
