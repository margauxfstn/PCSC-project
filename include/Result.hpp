/**
 * @file Result.hpp
 * @brief Ce que rend un solveur.
 *
 * Remarque du TA : ne pas converger est un résultat possible. On le décrit
 * avec un statut au lieu d'un simple booléen.
 */
#pragma once

#include <string>
#include <vector>

#include "Types.hpp"

/// Façon dont le calcul s'est terminé.
// "enum class" : une liste de valeurs nommées, sans conversion en int.
enum class Status {
    Converged,            ///< ||f(x)|| < tolérance
    MaxIterationsReached, ///< trop d'itérations
    Diverged,             ///< une valeur est devenue infinie ou NaN
    Stagnated,            ///< x ne bouge plus mais f(x) n'est pas assez petit
    Breakdown             ///< la méthode est bloquée (dérivée nulle...)
};

/// Nom lisible d'un statut.
inline std::string toString(Status status) {
    switch (status) {
        case Status::Converged: return "converged";
        case Status::MaxIterationsReached: return "maximum number of iterations reached";
        case Status::Diverged: return "diverged";
        case Status::Stagnated: return "stagnated";
        case Status::Breakdown: return "breakdown";
    }
    return "unknown";
}

/// Simple paquet de données (struct : tout est public), sans calcul.
/// On cherche UNE seule racine.
struct Result {
    Vector root;                 ///< dernière approximation
    double residual = 0.0;       ///< ||f(root)||
    int iterations = 0;          ///< nombre d'itérations effectuées
    Status status = Status::MaxIterationsReached;
    std::string message;         ///< explication en cas de Breakdown
    std::vector<Vector> history; ///< x_0, x_1, ... (pour étudier la convergence)

    bool converged() const { return status == Status::Converged; }
};
