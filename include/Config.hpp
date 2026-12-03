/**
 * @file Config.hpp
 * @brief Reading of the "key = value" input file.
 */
#pragma once

#include <istream>
#include <map>
#include <sstream>
#include <string>

#include "Exceptions.hpp"
#include "Types.hpp"

/**
 * @brief The settings of one run.
 *
 * This class ONLY reads and converts values. It does not know about the
 * solvers (one class = one responsibility, course week 9).
 */
class Config {
public:
    /// Reads from any stream (file or text, handy in tests).
    explicit Config(std::istream &input);

    /// Opens a file and reads it. "static": called without an object,
    /// Config::fromFile("...").
    static Config fromFile(const std::string &path);

    bool has(const std::string &key) const;
    std::string getString(const std::string &key) const;
    /// List of numbers separated by spaces, e.g. "x0 = 1 0.5".
    Vector getVector(const std::string &key) const;

    /// Required value of type T (double, int, bool...).
    template <typename T>
    T get(const std::string &key) const;

    /// Optional value: returns fallback if the key is missing.
    template <typename T>
    T get(const std::string &key, const T &fallback) const;

private:
    std::map<std::string, std::string> values_;
};

// Templates must be defined in the .hpp (course, week 6): the compiler needs
// the code to generate the version for each type T.
template <typename T>
T Config::get(const std::string &key) const {
    std::istringstream stream(getString(key));
    T value{};
    std::string extra;
    // Fails if the conversion fails OR if characters are left (e.g. "12abc").
    if (!(stream >> std::boolalpha >> value) || (stream >> extra)) {
        throw InputError("invalid value for key '" + key + "': " + getString(key));
    }
    return value;
}

template <typename T>
T Config::get(const std::string &key, const T &fallback) const {
    return has(key) ? get<T>(key) : fallback;
}
