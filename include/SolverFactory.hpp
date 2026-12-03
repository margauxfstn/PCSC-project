/**
 * @file SolverFactory.hpp
 * @brief Builds the right solver from the settings.
 */
#pragma once

#include <memory>

#include "Config.hpp"
#include "RootFinder.hpp"

/**
 * @brief The only place that knows all the solver classes.
 *
 * The rest of the program handles a RootFinder (polymorphism). Adding a
 * method = writing its class + adding a branch in create().
 */
class SolverFactory {
public:
    static std::unique_ptr<RootFinder> create(const Config &config);
};
