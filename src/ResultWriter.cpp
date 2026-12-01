/**
 * @file ResultWriter.cpp
 * @brief Implémentation de l'affichage.
 */
#include "ResultWriter.hpp"

#include <cstddef>
#include <iomanip>

void ResultWriter::write(const std::string &method, const Result &result, bool showHistory) {
    out_ << std::setprecision(15); // 15 chiffres significatifs

    // transpose() : affiche le vecteur sur une ligne.
    out_ << "method     : " << method << '\n'
         << "status     : " << toString(result.status) << '\n'
         << "root       : " << result.root.transpose() << '\n'
         << "residual   : " << result.residual << '\n'
         << "iterations : " << result.iterations << '\n';

    if (!result.message.empty()) {
        out_ << "message    : " << result.message << '\n';
    }
    if (showHistory) {
        for (std::size_t k = 0; k < result.history.size(); ++k) {
            out_ << "  x_" << k << " = " << result.history[k].transpose() << '\n';
        }
    }
}
