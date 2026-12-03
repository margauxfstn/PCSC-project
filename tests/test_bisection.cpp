/**
 * @file test_bisection.cpp
 * @brief Tests of the bisection method.
 */
#include <cmath>

#include "Bisection.hpp"
#include "Exceptions.hpp"
#include "FunctionLibrary.hpp"
#include "TestUtils.hpp"

int main() {
    const auto f = makeFunction("x2_minus_2");

    // known root, and the same solver can be reused
    Bisection solver(0.0, 2.0, 1e-10, 100);
    const Result first = solver.solve(*f);
    CHECK(first.converged());
    CHECK(std::abs(first.root(0) - std::sqrt(2.0)) < 1e-9);
    const Result second = solver.solve(*f);
    CHECK(second.iterations == first.iterations);

    // not enough iterations
    Bisection few(0.0, 2.0, 1e-14, 3);
    CHECK(few.solve(*f).status == Status::MaxIterationsReached);

    // tolerance impossible to reach: x no longer moves
    Bisection impossible(0.0, 2.0, 1e-300, 200);
    CHECK(impossible.solve(*f).status == Status::Stagnated);

    // invalid inputs
    Bisection noSignChange(2.0, 3.0, 1e-10, 100);
    CHECK_THROWS(noSignChange.solve(*f), InputError);
    CHECK_THROWS(Bisection(2.0, 1.0, 1e-10, 100), InputError);
    CHECK_THROWS(Bisection(0.0, 2.0, -1.0, 100), InputError);
    const auto system = makeFunction("circle_line");
    CHECK_THROWS(solver.solve(*system), InputError);

    return report();
}
