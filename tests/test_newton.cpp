/**
 * @file test_newton.cpp
 * @brief Tests of Newton, modified Newton and the chord method.
 */
#include <cmath>

#include "Chord.hpp"
#include "Exceptions.hpp"
#include "FunctionLibrary.hpp"
#include "ModifiedNewton.hpp"
#include "Newton.hpp"
#include "TestUtils.hpp"

int main() {
    const auto f = makeFunction("x2_minus_2");
    const Vector root = toVector(std::sqrt(2.0));

    // Newton: order 2
    Newton newton(toVector(2.0), 1e-12, 100);
    const Result n = newton.solve(*f);
    CHECK(n.converged());
    CHECK((n.root - root).norm() < 1e-9);
    CHECK(std::abs(estimateOrder(n.history, root) - 2.0) < 0.2);

    // modified Newton: order 1
    ModifiedNewton modified(toVector(1.5), 1e-10, 100);
    const Result m = modified.solve(*f);
    CHECK(m.converged());
    CHECK(std::abs(estimateOrder(m.history, root) - 1.0) < 0.1);

    // chord: order 1, no derivative
    const auto noDerivative = makeFunction("x2_minus_2_no_derivative");
    Chord chord(toVector(1.0), 0.0, 2.0, 1e-10, 100);
    const Result c = chord.solve(*noDerivative);
    CHECK(c.converged());
    CHECK(std::abs(estimateOrder(c.history, root) - 1.0) < 0.1);

    // double root: Newton drops back to order 1
    const auto doubleRoot = makeFunction("double_root");
    Newton slow(toVector(2.0), 1e-12, 100);
    const Result s = slow.solve(*doubleRoot);
    CHECK(s.converged());
    CHECK(std::abs(estimateOrder(s.history, toVector(1.0)) - 1.0) < 0.1);

    // breakdowns: zero derivative, zero slope
    Newton atZero(toVector(0.0), 1e-10, 100);
    CHECK(atZero.solve(*f).status == Status::Breakdown);
    Chord flat(toVector(0.5), -1.0, 1.0, 1e-10, 100);
    CHECK(flat.solve(*f).status == Status::Breakdown);

    // invalid inputs
    CHECK_THROWS(newton.solve(*noDerivative), InputError);
    const auto system = makeFunction("circle_line");
    CHECK_THROWS(newton.solve(*system), InputError); // x0 of the wrong size
    CHECK_THROWS(chord.solve(*system), InputError);

    // 2 x 2 system: same Newton class, order 2
    Vector x0(2);
    x0 << 1.0, 0.5;
    const Vector systemRoot = Vector::Constant(2, std::sqrt(2.0));
    Newton forSystem(x0, 1e-12, 100);
    const Result r = forSystem.solve(*system);
    CHECK(r.converged());
    CHECK((r.root - systemRoot).norm() < 1e-9);
    CHECK(std::abs(estimateOrder(r.history, systemRoot) - 2.0) < 0.2);

    ModifiedNewton modifiedForSystem(Vector::Constant(2, 1.5), 1e-10, 100);
    CHECK(modifiedForSystem.solve(*system).converged());

    return report();
}
