/**
 * @file SolverFactory.hpp
 * @brief Construit le bon solveur à partir des réglages.
 */
#pragma once

#include <memory>

#include "Config.hpp"
#include "RootFinder.hpp"

/**
 * @brief Le seul endroit qui connaît toutes les classes de solveurs.
 *
 * Le reste du programme manipule un RootFinder (polymorphisme). Ajouter une
 * méthode = écrire sa classe + ajouter une branche dans create().
 */
class SolverFactory {
public:
    static std::unique_ptr<RootFinder> create(const Config &config);
};
