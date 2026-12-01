/**
 * @file Config.hpp
 * @brief Lecture du fichier d'entrée "clé = valeur".
 */
#pragma once

#include <istream>
#include <map>
#include <sstream>
#include <string>

#include "Exceptions.hpp"
#include "Types.hpp"

/**
 * @brief Les réglages d'une exécution.
 *
 * Cette classe ne fait QUE lire et convertir les valeurs. Elle ne connaît pas
 * les solveurs (une classe = une responsabilité, cours semaine 9).
 */
class Config {
public:
    /// Lit depuis n'importe quel flux (fichier ou texte, pratique en test).
    explicit Config(std::istream &input);

    /// Ouvre un fichier et le lit. "static" : s'appelle sans objet,
    /// Config::fromFile("...").
    static Config fromFile(const std::string &path);

    bool has(const std::string &key) const;
    std::string getString(const std::string &key) const;
    /// Liste de nombres séparés par des espaces, ex. "x0 = 1 0.5".
    Vector getVector(const std::string &key) const;

    /// Valeur obligatoire de type T (double, int, bool...).
    template <typename T>
    T get(const std::string &key) const;

    /// Valeur facultative : rend fallback si la clé est absente.
    template <typename T>
    T get(const std::string &key, const T &fallback) const;

private:
    std::map<std::string, std::string> values_;
};

// Les templates doivent être définis dans le .hpp (cours, semaine 6) : le
// compilateur a besoin du code pour fabriquer la version de chaque type T.
template <typename T>
T Config::get(const std::string &key) const {
    std::istringstream stream(getString(key));
    T value{};
    std::string extra;
    // Échec si la conversion rate OU s'il reste des caractères (ex. "12abc").
    if (!(stream >> std::boolalpha >> value) || (stream >> extra)) {
        throw InputError("invalid value for key '" + key + "': " + getString(key));
    }
    return value;
}

template <typename T>
T Config::get(const std::string &key, const T &fallback) const {
    return has(key) ? get<T>(key) : fallback;
}
