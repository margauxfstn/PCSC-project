/**
 * @file Config.cpp
 * @brief Implémentation de la lecture du fichier d'entrée.
 */
#include "Config.hpp"

#include <fstream>
#include <set>
#include <vector>

// Un namespace anonyme rend son contenu privé à ce fichier.
namespace {

/// Clés acceptées. Une faute de frappe est ainsi signalée au lieu d'être
/// ignorée en silence. À compléter quand une méthode a un nouveau réglage.
const std::set<std::string> knownKeys{"method", "function", "tol", "max_iter", "a",
                                      "b",      "x0",       "phi", "print_history"};

/// Enlève les espaces au début et à la fin.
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
        // On coupe à partir de '#' (commentaire) puis on nettoie.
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
        // emplace rend une paire ; .second vaut false si la clé existait déjà.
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
    return Config(file); // le fichier se ferme tout seul à la fin
}

bool Config::has(const std::string &key) const { return values_.count(key) > 0; }

std::string Config::getString(const std::string &key) const {
    const auto it = values_.find(key);
    if (it == values_.end()) {
        throw InputError("missing key in the input file: " + key);
    }
    return it->second; // first = la clé, second = la valeur
}

Vector Config::getVector(const std::string &key) const {
    std::istringstream stream(getString(key));
    std::vector<double> numbers;
    double number = 0.0;
    while (stream >> number) {
        numbers.push_back(number);
    }
    // Si on n'a pas atteint la fin, c'est qu'un mot n'était pas un nombre.
    if (!stream.eof() || numbers.empty()) {
        throw InputError("invalid list of numbers for key '" + key + "'");
    }
    // Eigen::Map (cours, semaine 8) voit le std::vector comme un vecteur Eigen ;
    // le return en fait une copie.
    return Eigen::Map<Vector>(numbers.data(), static_cast<Eigen::Index>(numbers.size()));
}
