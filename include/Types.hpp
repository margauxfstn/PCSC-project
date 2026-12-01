/**
 * @file Types.hpp
 * @brief Types d'algèbre linéaire utilisés par toute la bibliothèque.
 *
 * Pourquoi des vecteurs partout ? Le TA demande que le code accepte
 * f : R^n -> R^m. Au lieu d'écrire le code deux fois (scalaire et système),
 * on écrit tout avec des vecteurs : le cas scalaire est simplement un
 * vecteur de taille 1.
 */
#pragma once

#include <Eigen/Dense>

// "using" crée un alias : on écrit Vector au lieu de Eigen::VectorXd.
using Vector = Eigen::VectorXd; ///< vecteur de doubles de taille dynamique
using Matrix = Eigen::MatrixXd; ///< matrice de doubles (dérivée / jacobienne)

/// Transforme un nombre en vecteur de taille 1.
// "inline" permet de définir la fonction dans un .hpp sans erreur au link.
inline Vector toVector(double value) { return Vector::Constant(1, value); }
