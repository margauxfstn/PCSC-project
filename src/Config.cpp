/**
 * @file Config.cpp
 * @brief Implementation of the input file reader.
 */
#include "Config.hpp"

#include <fstream>
#include <set>
#include <vector>

// An anonymous namespace makes its content private to this file.
namespace {

/// Accepted keys. A typo is thus reported instead of being silently
/// ignored. To be extended when a method gets a new setting.
const std::set<std::string> knownKeys{"method", "function", "tol", "max_iter", "a",
                                      "b",      "x0",       "phi", "print_history"};

/// Removes spaces at the beginning and at the end.
std::string trim(const std::string &text) {
    const auto first = text.find_first_not_of(" \t\r");
    if (first == std::string::npos) {
        return "";
    }
    const auto last = text.find_last_not_of(" \t\r");
    return text.substr(first, last - first + 1);
}

} // namespace

Config::Config(std::istream &input) {
    std::string line;
    int number = 0;
    while (std::getline(input, line)) {
        ++number;
        // Cut from '#' (comment) then clean up.
        line = trim(line.substr(0, line.find('#')));
        if (line.empty()) {
            continue;
        }
        const std::string where = "line " + std::to_string(number) + ": ";

        const auto equal = line.find('=');
        if (equal == std::string::npos) {
            throw InputError(where + "expected 'key = value'");
        }
        const std::string key = trim(line.substr(0, equal));
        const std::string value = trim(line.substr(equal + 1));

        if (knownKeys.count(key) == 0) {
            throw InputError(where + "unknown key '" + key + "'");
        }
        if (value.empty()) {
            throw InputError(where + "no value for key '" + key + "'");
        }
        // emplace returns a pair; .second is false if the key already existed.
        if (!values_.emplace(key, value).second) {
            throw InputError(where + "key '" + key + "' is given twice");
        }
    }
}

Config Config::fromFile(const std::string &path) {
    std::ifstream file(path);
    if (!file.is_open()) {
        throw InputError("cannot open the input file: " + path);
    }
    return Config(file); // the file closes by itself at the end
}

bool Config::has(const std::string &key) const { return values_.count(key) > 0; }

std::string Config::getString(const std::string &key) const {
    const auto it = values_.find(key);
    if (it == values_.end()) {
        throw InputError("missing key in the input file: " + key);
    }
    return it->second; // first = the key, second = the value
}

Vector Config::getVector(const std::string &key) const {
    std::istringstream stream(getString(key));
    std::vector<double> numbers;
    double number = 0.0;
    while (stream >> number) {
        numbers.push_back(number);
    }
    // If the end was not reached, a word was not a number.
    if (!stream.eof() || numbers.empty()) {
        throw InputError("invalid list of numbers for key '" + key + "'");
    }
    // Eigen::Map (course, week 8) views the std::vector as an Eigen vector;
    // the return makes a copy of it.
    return Eigen::Map<Vector>(numbers.data(), static_cast<Eigen::Index>(numbers.size()));
}
