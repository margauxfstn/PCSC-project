/**
 * @file FunctionLibrary.hpp
 * @brief Les fonctions disponibles dans le programme.
 *
 * Le fichier d'entrée choisit une fonction par son nom. Limite connue : on ne
 * peut pas y écrire une formule (le TA a cité SymEngine comme piste).
 */
#pragma once

#include <memory>
#include <string>

#include "Function.hpp"

/// Construit la fonction qui porte ce nom, ou lève InputError.
std::unique_ptr<Function> makeFunction(const std::string &name);
