/**
 * @file AitkenFixedPoint.cpp
 * @brief Implémentation de l'accélération d'Aitken.
 */
#include "AitkenFixedPoint.hpp"

Vector AitkenFixedPoint::initialize(const Function &f) {
    requireScalar(f, name());
    return FixedPoint::initialize(f); // le reste des vérifications est hérité
}

Vector AitkenFixedPoint::step(const Function &f, const Vector &x) {
    const Vector y = applyPhi(f, x);
    const Vector z = applyPhi(f, y);

    const double denominator = z(0) - 2.0 * y(0) + x(0);
    if (denominator == 0.0) {
        return z; // pas de division par zéro : on garde le point fixe simple
    }
    const double difference = y(0) - x(0);
    return toVector(x(0) - difference * difference / denominator);
}
