/**
 * @file ResultWriter.hpp
 * @brief Affichage d'un résultat.
 */
#pragma once

#include <ostream>
#include <string>

#include "Result.hpp"

/**
 * @brief Écrit un Result dans un flux (écran, fichier, texte de test).
 */
class ResultWriter {
public:
    /// On garde une référence : le flux doit vivre plus longtemps que l'objet.
    explicit ResultWriter(std::ostream &out) : out_(out) {}

    void write(const std::string &method, const Result &result, bool showHistory);

private:
    std::ostream &out_;
};
