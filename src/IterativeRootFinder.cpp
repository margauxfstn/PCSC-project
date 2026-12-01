/**
 * @file IterativeRootFinder.cpp
 * @brief La boucle commune à toutes les méthodes itératives.
 */
#include "IterativeRootFinder.hpp"

#include <cmath>
#include <limits>
#include <utility>

#include "Exceptions.hpp"

IterativeRootFinder::IterativeRootFinder(double tolerance, int maxIterations)
    : tolerance_(tolerance), maxIterations_(maxIterations) {
    // !(a > 0) est vrai aussi si a vaut NaN.
    if (!(tolerance > 0.0)) {
        throw InputError("the tolerance must be positive");
    }
    if (maxIterations <= 0) {
        throw InputError("the maximum number of iterations must be positive");
    }
}

std::optional<Status> IterativeRootFinder::checkStop(const Vector &x, double residual) const {
    if (!x.allFinite() || !std::isfinite(residual)) {
        return Status::Diverged;
    }
    if (residual < tolerance_) {
        return Status::Converged;
    }
    return std::nullopt; // pas de raison de s'arrêter
}

Result IterativeRootFinder::solve(const Function &f) {
    Result result;

    // 1. Point de départ (la classe fille vérifie les entrées).
    Vector x = initialize(f);
    double residual = f(x).norm(); // norme = valeur absolue en scalaire
    result.history.push_back(x);

    // x_0 est peut-être déjà une racine.
    std::optional<Status> status = checkStop(x, residual);

    // 2. Boucle : "!status" signifie "pas encore de raison de s'arrêter".
    while (!status && result.iterations < maxIterations_) {
        Vector next;
        try {
            next = step(f, x); // méthode virtuelle : dépend de la classe fille
        } catch (const NumericalError &error) {
            status = Status::Breakdown;
            result.message = error.what();
            break;
        }

        const double increment = (next - x).norm();
        x = std::move(next);
        residual = f(x).norm();
        ++result.iterations;
        result.history.push_back(x);

        status = checkStop(x, residual);

        // Si x ne change presque plus (à la précision d'un double) alors que
        // f(x) n'est pas petit, inutile de continuer. Attention : un petit pas
        // ne prouve PAS la convergence, d'où un statut différent.
        const double smallestStep = std::numeric_limits<double>::epsilon() * (1.0 + x.norm());
        if (!status && increment <= smallestStep) {
            status = Status::Stagnated;
        }
    }

    // 3. Remplir le résultat. value_or : la valeur, ou celle par défaut si vide.
    result.status = status.value_or(Status::MaxIterationsReached);
    result.root = x;
    result.residual = residual;
    return result;
}
