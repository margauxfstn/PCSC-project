/**
 * @file RootFinder.hpp
 * @brief Interface la plus générale d'un solveur.
 */
#pragma once

#include <string>

#include "Function.hpp"
#include "Result.hpp"

/**
 * @brief "Donne-moi f, je te rends une racine."
 *
 * Remarque 5 du TA : tous les solveurs ne sont pas itératifs (formule du
 * second degré). Cette classe ne parle donc ni de tolérance ni d'itérations.
 */
class RootFinder {
public:
    virtual ~RootFinder() = default;

    /// Cherche x tel que f(x) = 0.
    virtual Result solve(const Function &f) = 0;

    /// Nom de la méthode, pour l'affichage et les messages.
    virtual std::string name() const = 0;
};
