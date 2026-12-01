/**
 * @file test_fixed_point.cpp
 * @brief Tests du point fixe et d'Aitken.
 */
#include <cmath>

#include "AitkenFixedPoint.hpp"
#include "Exceptions.hpp"
#include "FixedPoint.hpp"
#include "FunctionLibrary.hpp"
#include "TestUtils.hpp"

int main() {
    const auto f = makeFunction("x_minus_cos"); // phi par défaut : cos(x)
    const Vector root = toVector(0.7390851332151607);

    FixedPoint plain(toVector(0.5), nullptr, 1e-10, 100);
    const Result p = plain.solve(*f);
    CHECK(p.converged());
    CHECK((p.root - root).norm() < 1e-9);
    CHECK(std::abs(estimateOrder(p.history, root) - 1.0) < 0.1);

    // Aitken : beaucoup moins d'itérations, ordre proche de 2
    AitkenFixedPoint aitken(toVector(0.5), nullptr, 1e-10, 100);
    const Result a = aitken.solve(*f);
    CHECK(a.converged());
    CHECK((a.root - root).norm() < 1e-9);
    CHECK(4 * a.iterations < p.iterations);
    CHECK(estimateOrder(a.history, root) > 1.5);

    // phi donnée explicitement
    const auto cubic = makeFunction("cubic");
    FixedPoint withPhi(toVector(1.0), makeFunction("cubic_phi"), 1e-10, 100);
    CHECK(withPhi.solve(*cubic).converged());

    // mauvaise phi : x -> x^2 part à l'infini
    const auto parabola = makeFunction("x2_minus_2");
    FixedPoint divergent(toVector(2.0),
                         makeScalarFunction([](double x) { return x * x; }), 1e-10, 100);
    CHECK(divergent.solve(*parabola).status == Status::Diverged);

    // dimensions incompatibles
    const auto system = makeFunction("circle_line");
    CHECK_THROWS(withPhi.solve(*system), InputError);
    CHECK_THROWS(aitken.solve(*system), InputError);

    return report();
}
