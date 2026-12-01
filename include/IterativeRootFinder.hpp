/**
 * @file IterativeRootFinder.hpp
 * @brief Classe mère des méthodes itératives : elle possède la boucle.
 */
#pragma once

#include <optional>

#include "RootFinder.hpp"

/**
 * @brief x_{k+1} = step(x_k) jusqu'à un critère d'arrêt.
 *
 * C'est l'idée la plus importante du projet : la boucle, les critères d'arrêt,
 * l'historique et la détection des échecs sont écrits UNE SEULE FOIS ici.
 * Une nouvelle méthode écrit seulement :
 *  - initialize() : vérifier les entrées et rendre x_0 ;
 *  - step()       : calculer x_{k+1} à partir de x_k.
 * (Ce schéma s'appelle le "template method pattern".)
 */
class IterativeRootFinder : public RootFinder {
public:
    /// @param tolerance     on s'arrête quand ||f(x)|| < tolerance
    /// @param maxIterations nombre maximal d'itérations
    IterativeRootFinder(double tolerance, int maxIterations);

    /// "final" : les classes filles ne peuvent pas réécrire la boucle.
    Result solve(const Function &f) final;

protected: // visible par les classes filles, pas de l'extérieur
    virtual Vector initialize(const Function &f) = 0;

    /// Peut lever NumericalError si la méthode est bloquée.
    virtual Vector step(const Function &f, const Vector &x) = 0;

private:
    /// Dit s'il faut s'arrêter. std::optional (cours, semaine 7) : la
    /// fonction rend soit un statut, soit "rien" (on continue).
    std::optional<Status> checkStop(const Vector &x, double residual) const;

    double tolerance_;
    int maxIterations_;
};
