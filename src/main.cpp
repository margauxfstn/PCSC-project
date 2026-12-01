/**
 * @file main.cpp
 * @brief Exécutable central.
 *
 * Usage : ./solver <fichier_d_entree>
 * Code de sortie : 0 convergé, 1 erreur d'entrée, 2 pas convergé.
 *
 * main() raconte seulement l'histoire d'une exécution :
 * lire -> construire -> résoudre -> écrire.
 */
#include <exception>
#include <iostream>

#include "Config.hpp"
#include "FunctionLibrary.hpp"
#include "ResultWriter.hpp"
#include "SolverFactory.hpp"

// argc = nombre d'arguments, argv = les arguments (argv[0] = nom du programme).
int main(int argc, char *argv[]) {
    if (argc != 2) {
        std::cerr << "Usage: " << argv[0] << " <input_file>\n";
        return 1;
    }
    try {
        // 1. lire
        const Config config = Config::fromFile(argv[1]);
        const bool showHistory = config.get<bool>("print_history", false);

        // 2. construire ("auto" : le compilateur déduit le type)
        const auto f = makeFunction(config.getString("function"));
        const auto solver = SolverFactory::create(config);

        // 3. résoudre (*f : l'objet pointé)
        const Result result = solver->solve(*f);

        // 4. écrire
        ResultWriter(std::cout).write(solver->name(), result, showHistory);
        return result.converged() ? 0 : 2;
    } catch (const std::exception &error) {
        // Attrape toutes nos erreurs (elles héritent de std::exception).
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }
}
