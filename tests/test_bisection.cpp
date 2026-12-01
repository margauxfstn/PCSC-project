/**
 * @file test_bisection.cpp
 * @brief Tests de la bissection.
 */
#include <cmath>

#include "Bisection.hpp"
#include "Exceptions.hpp"
#include "FunctionLibrary.hpp"
#include "TestUtils.hpp"

int main() {
    const auto f = makeFunction("x2_minus_2");

    // racine connue, et le même solveur est réutilisable
    Bisection solver(0.0, 2.0, 1e-10, 100);
    const Result first = solver.solve(*f);
    CHECK(first.converged());
    CHECK(std::abs(first.root(0) - std::sqrt(2.0)) < 1e-9);
    const Result second = solver.solve(*f);
    CHECK(second.iterations == first.iterations);

    // pas assez d'itérations
    Bisection few(0.0, 2.0, 1e-14, 3);
    CHECK(few.solve(*f).status == Status::MaxIterationsReached);

    // tolérance impossible à atteindre : x ne bouge plus
    Bisection impossible(0.0, 2.0, 1e-300, 200);
    CHECK(impossible.solve(*f).status == Status::Stagnated);

    // entrées invalides
    Bisection noSignChange(2.0, 3.0, 1e-10, 100);
    CHECK_THROWS(noSignChange.solve(*f), InputError);
    CHECK_THROWS(Bisection(2.0, 1.0, 1e-10, 100), InputError);
    CHECK_THROWS(Bisection(0.0, 2.0, -1.0, 100), InputError);
    const auto system = makeFunction("circle_line");
    CHECK_THROWS(solver.solve(*system), InputError);

    return report();
}
