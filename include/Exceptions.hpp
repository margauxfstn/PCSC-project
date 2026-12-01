/**
 * @file Exceptions.hpp
 * @brief Les erreurs que la bibliothèque peut lever.
 *
 * Cours (semaine 7) : une exception hérite de std::runtime_error, ce qui
 * donne gratuitement la méthode what() avec le message d'erreur.
 *
 * Il y a deux familles :
 *  - InputError     : l'utilisateur a demandé quelque chose d'impossible
 *                     (mauvais intervalle, clé manquante, pas de dérivée...).
 *                     Le programme s'arrête avec un message.
 *  - NumericalError : la méthode est bloquée pendant le calcul (dérivée
 *                     nulle). Ce n'est pas un bug : la boucle l'attrape et la
 *                     note dans le résultat.
 */
#pragma once

#include <stdexcept>

/// Classe mère de toutes les erreurs de la bibliothèque.
class SolverError : public std::runtime_error {
public:
    // "using" réutilise les constructeurs de la classe mère : on peut donc
    // écrire SolverError("message") sans réécrire de constructeur.
    using std::runtime_error::runtime_error;
};

/// Entrée invalide.
class InputError : public SolverError {
public:
    using SolverError::SolverError;
};

/// La méthode ne peut pas continuer le calcul.
class NumericalError : public SolverError {
public:
    using SolverError::SolverError;
};
