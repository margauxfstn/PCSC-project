/**
 * @file AitkenFixedPoint.hpp
 * @brief Fixed-point method accelerated by Aitken's Delta^2 process.
 */
#pragma once

#include <string>

#include "FixedPoint.hpp"

/**
 * @brief From x, compute y = phi(x) and z = phi(y), then
 *        x_next = x - (y - x)^2 / (z - 2y + x).
 *
 * We restart from the accelerated point (Steffensen form): convergence
 * usually becomes quadratic, without any derivative. Each iteration costs two
 * evaluations of phi. Limitation: scalar functions only.
 */
class AitkenFixedPoint : public FixedPoint {
public:
    using FixedPoint::FixedPoint;

    std::string name() const override { return "fixed point with Aitken"; }

protected:
    Vector initialize(const Function &f) override;
    Vector step(const Function &f, const Vector &x) override;
};
