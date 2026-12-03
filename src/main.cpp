/**
 * @file main.cpp
 * @brief Main executable.
 *
 * Usage: ./solver <input_file>
 * Exit code: 0 converged, 1 input error, 2 did not converge.
 *
 * main() only tells the story of one run:
 * read -> build -> solve -> write.
 */
#include <exception>
#include <iostream>

#include "Config.hpp"
#include "FunctionLibrary.hpp"
#include "ResultWriter.hpp"
#include "SolverFactory.hpp"

// argc = number of arguments, argv = the arguments (argv[0] = program name).
int main(int argc, char *argv[]) {
    if (argc != 2) {
        std::cerr << "Usage: " << argv[0] << " <input_file>\n";
        return 1;
    }
    try {
        // 1. read
        const Config config = Config::fromFile(argv[1]);
        const bool showHistory = config.get<bool>("print_history", false);

        // 2. build ("auto": the compiler deduces the type)
        const auto f = makeFunction(config.getString("function"));
        const auto solver = SolverFactory::create(config);

        // 3. solve (*f: the pointed-to object)
        const Result result = solver->solve(*f);

        // 4. write
        ResultWriter(std::cout).write(solver->name(), result, showHistory);
        return result.converged() ? 0 : 2;
    } catch (const std::exception &error) {
        // Catches all our errors (they inherit from std::exception).
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }
}
