/**
 * @file test_config.cpp
 * @brief Tests de la lecture des entrées et de la fabrique.
 */
#include <sstream>
#include <string>

#include "Config.hpp"
#include "Exceptions.hpp"
#include "FunctionLibrary.hpp"
#include "SolverFactory.hpp"
#include "TestUtils.hpp"

/// Lit une configuration depuis un texte au lieu d'un fichier.
static Config parse(const std::string &text) {
    std::istringstream stream(text);
    return Config(stream);
}

int main() {
    const Config config = parse("# commentaire\n"
                                "method = newton   # autre commentaire\n"
                                "\n"
                                "x0 = 1 0.5\n"
                                "max_iter = 20\n");
    CHECK(config.getString("method") == "newton");
    CHECK(config.getVector("x0").size() == 2);
    CHECK(config.get<int>("max_iter") == 20);
    CHECK(config.get<double>("tol", 5.0) == 5.0); // valeur par défaut

    // erreurs de lecture
    CHECK_THROWS(parse("tolerance = 1\n"), InputError); // clé inconnue
    CHECK_THROWS(parse("method newton\n"), InputError); // pas de '='
    CHECK_THROWS(parse("tol = 1\ntol = 2\n"), InputError);
    CHECK_THROWS(parse("tol =\n"), InputError);
    CHECK_THROWS(parse("tol = 1e-3abc\n").get<double>("tol"), InputError);
    CHECK_THROWS(parse("x0 = 1 deux\n").getVector("x0"), InputError);
    CHECK_THROWS(config.getString("function"), InputError); // clé absente
    CHECK_THROWS(Config::fromFile("does_not_exist.cfg"), InputError);

    // fabrique : chaque méthode résout la cubique
    const auto cubic = makeFunction("cubic");
    for (const std::string method :
         {"bisection", "newton", "modified_newton", "chord", "fixed_point", "aitken"}) {
        const Config run = parse("method = " + method +
                                 "\na = 1\nb = 2\nx0 = 1.5\nphi = cubic_phi\n");
        CHECK(SolverFactory::create(run)->solve(*cubic).converged());
    }
    CHECK_THROWS(SolverFactory::create(parse("method = magic\n")), InputError);
    CHECK_THROWS(makeFunction("unknown"), InputError);

    return report();
}
