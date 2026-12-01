/**
 * @file ModifiedNewton.cpp
 * @brief Implémentation de Newton modifié.
 */
#include "ModifiedNewton.hpp"

void ModifiedNewton::prepare(const Function &f) {
    Newton::prepare(f); // garde la vérification "dérivée disponible"
    frozen_.reset();    // oublie la matrice d'un calcul précédent
}

Matrix ModifiedNewton::iterationMatrix(const Function &f, const Vector &x) {
    if (!frozen_) {
        // Premier appel : x vaut x_0.
        frozen_ = Newton::iterationMatrix(f, x);
    }
    return *frozen_; // * donne la valeur contenue dans l'optional
}
