/**
 * @file TestUtils.hpp
 * @brief Petits outils pour les tests (sans bibliothèque externe).
 */
#pragma once

#include <cmath>
#include <iostream>
#include <vector>

#include "Types.hpp"

inline int failures = 0; ///< nombre de vérifications ratées

// Une macro est nécessaire pour afficher le texte de la condition (#condition)
// et le numéro de ligne. On n'utilise pas assert, désactivé en mode Release.
#define CHECK(condition)                                                                 \
    do {                                                                                 \
        if (!(condition)) {                                                              \
            std::cerr << __FILE__ << ":" << __LINE__ << " FAILED: " #condition "\n";     \
            ++failures;                                                                  \
        }                                                                                \
    } while (0)

/// Vérifie que l'expression lève bien une exception du type donné.
#define CHECK_THROWS(expression, ExceptionType)                                          \
    do {                                                                                 \
        bool caught = false;                                                             \
        try {                                                                            \
            expression;                                                                  \
        } catch (const ExceptionType &) {                                                \
            caught = true;                                                               \
        }                                                                                \
        if (!caught) {                                                                   \
            std::cerr << __FILE__ << ":" << __LINE__ << " no exception: " #expression    \
                      << "\n";                                                           \
            ++failures;                                                                  \
        }                                                                                \
    } while (0)

/**
 * @brief Estime l'ordre de convergence p à partir des trois dernières erreurs :
 *        p = log(e2/e1) / log(e1/e0).
 *
 * Les erreurs proches de la précision machine sont ignorées (elles ne sont
 * plus que du bruit). Rend 0 s'il n'y a pas assez de points.
 */
inline double estimateOrder(const std::vector<Vector> &history, const Vector &exactRoot) {
    std::vector<double> errors;
    for (const auto &x : history) {
        const double error = (x - exactRoot).norm();
        if (error > 1e-13) {
            errors.push_back(error);
        }
    }
    if (errors.size() < 3) {
        return 0.0;
    }
    const auto n = errors.size();
    return std::log(errors[n - 1] / errors[n - 2]) / std::log(errors[n - 2] / errors[n - 3]);
}

/// À retourner à la fin de main() : 0 si tout a réussi.
inline int report() { return failures == 0 ? 0 : 1; }
