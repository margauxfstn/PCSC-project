/**
 * @file SolverFactory.cpp
 * @brief Implémentation de la fabrique de solveurs.
 */
#include "SolverFactory.hpp"

#include <utility>

#include "AitkenFixedPoint.hpp"
#include "Bisection.hpp"
#include "Chord.hpp"
#include "Exceptions.hpp"
#include "FixedPoint.hpp"
#include "FunctionLibrary.hpp"
#include "ModifiedNewton.hpp"
#include "Newton.hpp"

std::unique_ptr<RootFinder> SolverFactory::create(const Config &config) {
    const std::string method = config.getString("method");
    // Réglages communs, avec une valeur par défaut.
    const double tolerance = config.get<double>("tol", 1e-10);
    const int maxIterations = config.get<int>("max_iter", 100);

    if (method == "bisection") {
        return std::make_unique<Bisection>(config.get<double>("a"), config.get<double>("b"),
                                           tolerance, maxIterations);
    }
    if (method == "newton") {
        return std::make_unique<Newton>(config.getVector("x0"), tolerance, maxIterations);
    }
    if (method == "modified_newton") {
        return std::make_unique<ModifiedNewton>(config.getVector("x0"), tolerance,
                                                maxIterations);
    }
    if (method == "chord") {
        return std::make_unique<Chord>(config.getVector("x0"), config.get<double>("a"),
                                       config.get<double>("b"), tolerance, maxIterations);
    }
    if (method == "fixed_point" || method == "aitken") {
        std::unique_ptr<Function> phi; // vide : phi(x) = x - f(x)
        if (config.has("phi")) {
            phi = makeFunction(config.getString("phi"));
        }
        if (method == "aitken") {
            return std::make_unique<AitkenFixedPoint>(config.getVector("x0"), std::move(phi),
                                                      tolerance, maxIterations);
        }
        return std::make_unique<FixedPoint>(config.getVector("x0"), std::move(phi), tolerance,
                                            maxIterations);
    }
    throw InputError("unknown method: " + method);
}
