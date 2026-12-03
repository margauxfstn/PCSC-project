# Plan de commits pour le dépôt de rendu

16 commits, du squelette vers le projet complet. Chaque commit **compile** et
ses tests passent (chaque fichier n'utilise que ce qui existe déjà).

Conventions :
- **Créer (final)** : copier le fichier tel quel depuis ce dépôt.
- **Créer (réduit)** : copier le fichier final puis retirer les blocs indiqués ;
  ils seront remis dans un commit suivant.
- **Modifier** : seulement ce qu'il faut ajouter.

Au 16e commit, tous les fichiers sont identiques à ce dépôt
(`diff -r` entre les deux pour vérifier). Ne pas copier ce fichier-ci.

---

## 1. `Initial commit`

**Créer (réduit)**
- `.gitignore` : sans les 2 dernières lignes (`# Doxygen output` et `docs/`).
- `README.md` :
  ```markdown
  # Project 3: non-linear systems

  Solve **f(x) = 0** for f : R^n -> R^m.
  ```

---

## 2. `Add build system, linear algebra types and Function interface`

**Créer (final)** : `include/Types.hpp`, `include/Exceptions.hpp`,
`include/Function.hpp`, `src/Function.cpp`

**Créer (réduit)** `CMakeLists.txt` : lignes 1 à 39 du fichier final (jusqu'au `endif()` du bloc `if(NOT MSVC)`), avec une
seule source dans la bibliothèque :
```cmake
add_library(rootfinding
    src/Function.cpp)
```
(pas encore les sections « Exécutable central » ni « Tests »).

---

## 3. `Add Result, RootFinder interface and the common iteration loop`

**Créer (final)** : `include/Result.hpp`, `include/RootFinder.hpp`,
`include/IterativeRootFinder.hpp`, `src/IterativeRootFinder.cpp`

**Modifier** `CMakeLists.txt` — dans `add_library`, après `src/Function.cpp` :
```cmake
    src/IterativeRootFinder.cpp
```
(la `)` reste après la dernière source, ici comme dans tous les commits suivants).

---

## 4. `Add a library of test functions`

**Créer (réduit)** `include/FunctionLibrary.hpp` (final) et
`src/FunctionLibrary.cpp` en gardant **seulement** `x2_minus_2` et
`circle_line` ; retirer :
- les blocs `x2_minus_2_no_derivative`, `x_minus_cos`, `cubic`, `double_root` ;
- toute la section `// --- fonctions d'itération phi ...` (`cos`, `cubic_phi`).

**Modifier** `CMakeLists.txt` — après `src/IterativeRootFinder.cpp` :
```cmake
    src/FunctionLibrary.cpp
```

---

## 5. `Add bisection method with unit tests`

**Créer (final)** : `include/Bisection.hpp`, `src/Bisection.cpp`,
`tests/TestUtils.hpp`, `tests/test_bisection.cpp`

**Créer (réduit)** `tests/CMakeLists.txt` :
```cmake
# Tests unitaires : un exécutable par fichier test_<nom>.cpp
foreach(name IN ITEMS bisection)
    add_executable(test_${name} test_${name}.cpp)
    target_link_libraries(test_${name} PRIVATE rootfinding)
    add_test(NAME ${name} COMMAND test_${name})
endforeach()
```

**Modifier** `CMakeLists.txt`
- après `src/IterativeRootFinder.cpp` : `    src/Bisection.cpp`
- à la fin du fichier :
  ```cmake

  # --- Tests ----------------------------------------------------------------------
  enable_testing()
  add_subdirectory(tests)
  ```

---

## 6. `Add Newton's method (scalar and systems)`

**Créer (final)** : `include/Newton.hpp`, `src/Newton.cpp`

**Créer (réduit)** `tests/test_newton.cpp` — retirer :
- `#include "Chord.hpp"` et `#include "ModifiedNewton.hpp"` ;
- le bloc `// Newton modifié : ordre 1` (commentaire + 4 lignes + ligne vide) ;
- dans le bloc `// corde` : le commentaire et les 4 lignes `Chord chord...`,
  `const Result c...`, et les 2 `CHECK` (**garder** `const auto noDerivative = ...`) ;
- `Chord flat(...)` et `CHECK(flat.solve(*f)...)` (le commentaire devient `// blocage : dérivée nulle`) ;
- `CHECK_THROWS(chord.solve(*system), InputError);` ;
- les 2 lignes `ModifiedNewton modifiedForSystem...` / `CHECK(modifiedForSystem...)`
  (et la ligne vide avant).

**Modifier**
- `CMakeLists.txt` — après `src/Bisection.cpp` : `    src/Newton.cpp`
- `tests/CMakeLists.txt` : `foreach(name IN ITEMS bisection newton)`
- `src/FunctionLibrary.cpp` — après le bloc `x2_minus_2` :
  ```cpp
      if (name == "x2_minus_2_no_derivative") {
          return makeScalarFunction([](double x) { return x * x - 2.0; });
      }
  ```
  puis, juste avant `circle_line` (sa section `// --- système...`) :
  ```cpp
      if (name == "double_root") { // racine double en 1 : Newton ralentit
          return makeScalarFunction([](double x) { return (x - 1.0) * (x - 1.0); },
                                    [](double x) { return 2.0 * (x - 1.0); });
      }
  ```

---

## 7. `Add modified Newton method (frozen derivative)`

**Créer (final)** : `include/ModifiedNewton.hpp`, `src/ModifiedNewton.cpp`

**Modifier**
- `CMakeLists.txt` — après `src/Newton.cpp` : `    src/ModifiedNewton.cpp`
- `tests/test_newton.cpp`
  - `#include "ModifiedNewton.hpp"` (avant `#include "Newton.hpp"`) ;
  - après le bloc Newton :
    ```cpp
        // Newton modifié : ordre 1
        ModifiedNewton modified(toVector(1.5), 1e-10, 100);
        const Result m = modified.solve(*f);
        CHECK(m.converged());
        CHECK(std::abs(estimateOrder(m.history, root) - 1.0) < 0.1);
    ```
  - à la fin, avant `return report();` :
    ```cpp
        ModifiedNewton modifiedForSystem(Vector::Constant(2, 1.5), 1e-10, 100);
        CHECK(modifiedForSystem.solve(*system).converged());
    ```

---

## 8. `Add chord method`

**Créer (final)** : `include/Chord.hpp`, `src/Chord.cpp`

**Modifier**
- `CMakeLists.txt` — après `src/ModifiedNewton.cpp` : `    src/Chord.cpp`
- `tests/test_newton.cpp`
  - `#include "Chord.hpp"` (premier include après `<cmath>`) ;
  - autour de `const auto noDerivative = ...` :
    ```cpp
        // corde : ordre 1, sans dérivée
        const auto noDerivative = makeFunction("x2_minus_2_no_derivative");
        Chord chord(toVector(1.0), 0.0, 2.0, 1e-10, 100);
        const Result c = chord.solve(*noDerivative);
        CHECK(c.converged());
        CHECK(std::abs(estimateOrder(c.history, root) - 1.0) < 0.1);
    ```
  - après `CHECK(atZero.solve(*f)...)` :
    ```cpp
        Chord flat(toVector(0.5), -1.0, 1.0, 1e-10, 100);
        CHECK(flat.solve(*f).status == Status::Breakdown);
    ```
    (et le commentaire devient `// blocages : dérivée nulle, pente nulle`) ;
  - après `CHECK_THROWS(newton.solve(*system), ...)` :
    ```cpp
        CHECK_THROWS(chord.solve(*system), InputError);
    ```

---

## 9. `Add fixed-point iteration`

**Créer (final)** : `include/FixedPoint.hpp`, `src/FixedPoint.cpp`

**Créer (réduit)** `tests/test_fixed_point.cpp` — retirer :
- `#include "AitkenFixedPoint.hpp"` ;
- le bloc `// Aitken : ...` (commentaire + 6 lignes + ligne vide) ;
- `CHECK_THROWS(aitken.solve(*system), InputError);`

**Modifier**
- `CMakeLists.txt` — après `src/Chord.cpp` : `    src/FixedPoint.cpp`
- `tests/CMakeLists.txt` : `foreach(name IN ITEMS bisection newton fixed_point)`
- `src/FunctionLibrary.cpp` — après `x2_minus_2_no_derivative` :
  ```cpp
      if (name == "x_minus_cos") { // racine : environ 0.739085
          return makeScalarFunction([](double x) { return x - std::cos(x); },
                                    [](double x) { return 1.0 + std::sin(x); });
      }
      if (name == "cubic") { // racine : environ 1.521380
          return makeScalarFunction([](double x) { return x * x * x - x - 2.0; },
                                    [](double x) { return 3.0 * x * x - 1.0; });
      }
  ```
  et après `double_root`, avant la section système :
  ```cpp

      // --- fonctions d'itération phi pour le point fixe ---------------------
      if (name == "cos") {
          return makeScalarFunction([](double x) { return std::cos(x); });
      }
      if (name == "cubic_phi") { // x = racine cubique de (x + 2)
          return makeScalarFunction([](double x) { return std::cbrt(x + 2.0); });
      }
  ```

---

## 10. `Add Aitken acceleration of the fixed-point method`

**Créer (final)** : `include/AitkenFixedPoint.hpp`, `src/AitkenFixedPoint.cpp`

**Modifier**
- `CMakeLists.txt` — après `src/FixedPoint.cpp` : `    src/AitkenFixedPoint.cpp`
- `tests/test_fixed_point.cpp`
  - `#include "AitkenFixedPoint.hpp"` (premier include après `<cmath>`) ;
  - après le bloc `plain` :
    ```cpp
        // Aitken : beaucoup moins d'itérations, ordre proche de 2
        AitkenFixedPoint aitken(toVector(0.5), nullptr, 1e-10, 100);
        const Result a = aitken.solve(*f);
        CHECK(a.converged());
        CHECK((a.root - root).norm() < 1e-9);
        CHECK(4 * a.iterations < p.iterations);
        CHECK(estimateOrder(a.history, root) > 1.5);
    ```
  - à la fin : `    CHECK_THROWS(aitken.solve(*system), InputError);`

---

## 11. `Add input file reader (Config)`

**Créer (final)** : `include/Config.hpp`, `src/Config.cpp`

**Créer (réduit)** `tests/test_config.cpp` — retirer :
- `#include "FunctionLibrary.hpp"` et `#include "SolverFactory.hpp"` ;
- tout le bloc depuis `// fabrique : chaque méthode résout la cubique` jusqu'à
  `CHECK_THROWS(makeFunction("unknown"), InputError);` inclus (+ ligne vide).

**Modifier**
- `CMakeLists.txt` — après `src/AitkenFixedPoint.cpp` : `    src/Config.cpp`
  (donc avant `src/FunctionLibrary.cpp`)
- `tests/CMakeLists.txt` : `foreach(name IN ITEMS bisection newton fixed_point config)`

---

## 12. `Add SolverFactory to build a solver from the configuration`

**Créer (final)** : `include/SolverFactory.hpp`, `src/SolverFactory.cpp`

**Modifier**
- `CMakeLists.txt` — après `src/FunctionLibrary.cpp` : `    src/SolverFactory.cpp`
- `tests/test_config.cpp` : remettre les deux includes et, avant `return report();` :
  ```cpp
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

  ```

---

## 13. `Add result output and the solver executable`

**Créer (final)** : `include/ResultWriter.hpp`, `src/ResultWriter.cpp`, `src/main.cpp`

**Modifier**
- `CMakeLists.txt`
  - après `src/SolverFactory.cpp` : `    src/ResultWriter.cpp`
  - entre le bloc `if(NOT MSVC) ... endif()` et la section Tests :
    ```cmake

    # --- Exécutable central -------------------------------------------------------
    add_executable(solver src/main.cpp)
    target_link_libraries(solver PRIVATE rootfinding)
    ```
- `README.md` — ajouter les sections `## Compilation` (sans la ligne
  `Documentation: ...`) et `## Usage` (jusqu'à `Exit code: ...`).

---

## 14. `Add example input files and end-to-end tests`

**Créer (final)** : les 7 fichiers `examples/*.cfg`

**Modifier** `tests/CMakeLists.txt` — à la fin :
```cmake

# Tests de bout en bout : le programme doit réussir sur chaque exemple
file(GLOB examples ${PROJECT_SOURCE_DIR}/examples/*.cfg)
foreach(example IN LISTS examples)
    get_filename_component(name ${example} NAME_WE)
    add_test(NAME example_${name} COMMAND solver ${example})
endforeach()
```

---

## 15. `Add Doxygen configuration`

**Créer (final)** : `Doxyfile`

**Modifier**
- `.gitignore` — à la fin :
  ```
  # Doxygen output
  docs/
  ```
- `README.md` — dans `## Compilation`, après le bloc bash :
  ```markdown

  Documentation: `doxygen Doxyfile`, then open `docs/html/index.html`.
  ```

---

## 16. `Document architecture, design choices, tests and limitations`

**Modifier** `README.md` — ajouter après `## Usage` les sections
`## Program flow`, `## Architecture`, `## Design choices`, `## Tests`,
`## Known limitations`, `## Future work`, `## Use of an LLM`
(et la ligne `> Draft ...` si vous la gardez — à relire avant de rendre).

---

## Vérification à chaque commit

```bash
cmake -S . -B build && cmake --build build && ctest --test-dir build --output-on-failure
```
