/**
 * @file FunctionLibrary.hpp
 * @brief The functions available in the program.
 *
 * The input file chooses a function by its name. Known limitation: a formula
 * cannot be written in it (the TA mentioned SymEngine as an option).
 */
#pragma once

#include <memory>
#include <string>

#include "Function.hpp"

/// Builds the function with this name, or throws InputError.
std::unique_ptr<Function> makeFunction(const std::string &name);
