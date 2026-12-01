# Projet 3 : systèmes non linéaires

> Brouillon à relire, adapter et traduire en anglais avant le rendu.

Résoudre **f(x) = 0** pour f : R^n -> R^m.

## Compilation

Il faut un compilateur C++20 et CMake. Eigen 3.4.0 est téléchargé au premier
chargement s'il n'est pas installé.

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

Documentation : `doxygen Doxyfile`, puis ouvrir `docs/html/index.html`.

## Utilisation

```bash
./build/solver examples/newton.cfg
```

Le fichier d'entrée contient des lignes `clé = valeur` (`#` : commentaire).

| Clé | Méthodes | Signification | Défaut |
|---|---|---|---|
| `method` | toutes | `bisection`, `newton`, `modified_newton`, `chord`, `fixed_point`, `aitken` | |
| `function` | toutes | nom de f | |
| `tol` | toutes | arrêt quand \|\|f(x)\|\| < tol | `1e-10` |
| `max_iter` | toutes | nombre maximal d'itérations | `100` |
| `a`, `b` | bisection, chord | intervalle | |
| `x0` | toutes sauf bisection | point de départ (ex. `1 0.5`) | |
| `phi` | fixed_point, aitken | fonction d'itération | `x - f(x)` |
| `print_history` | toutes | `true` pour afficher les itérés | `false` |

Fonctions : `x2_minus_2`, `x2_minus_2_no_derivative`, `x_minus_cos`, `cubic`,
`double_root`, `circle_line` (système 2 x 2). Pour `phi` : `cos`, `cubic_phi`.

Code de sortie : `0` convergé, `1` erreur d'entrée, `2` pas convergé.

## Déroulement d'une exécution

lire (`Config`) -> construire (`makeFunction`, `SolverFactory`) ->
résoudre (`RootFinder::solve`) -> écrire (`ResultWriter`)

## Architecture

```
Function (abstraite)             f(x), dérivée facultative
└── LambdaFunction

RootFinder (abstraite)           solve(f), name()
└── IterativeRootFinder          boucle, critères d'arrêt, échecs
    ├── Bisection
    ├── Newton                   A delta = -f(x), A = f'(x_k)
    │   ├── ModifiedNewton       A = f'(x_0)
    │   └── Chord                A = (f(b) - f(a)) / (b - a)
    └── FixedPoint               x = phi(x)
        └── AitkenFixedPoint

Result, Config, SolverFactory, ResultWriter, makeFunction
```

## Choix de conception

- Vecteurs partout : le cas scalaire est n = m = 1.
- `RootFinder` ne suppose pas une méthode itérative.
- La boucle est écrite une seule fois.
- Newton, Newton modifié et la corde ne diffèrent que par `iterationMatrix()`.
- Une méthode vérifie ses besoins (dérivée, dimensions) avant de calculer.
- Entrée invalide : exception. Calcul sans succès : `Status` dans `Result`.

## Tests

- `bisection` : racine connue, réutilisation, échecs, entrées invalides.
- `newton` : ordres de convergence (2 pour Newton ; 1 pour Newton modifié, la
  corde et une racine double), blocages, dérivée absente, système.
- `fixed_point` : point fixe (ordre 1), Aitken, divergence, dimensions.
- `config` : lecture, erreurs, fabrique.
- `example_*` : le programme réussit sur chaque fichier de `examples/`.

## Limites connues

- Une seule racine est cherchée, elle dépend du point de départ.
- L'interface accepte m != n, mais aucune méthode ne le résout.
- Bissection, corde et Aitken : cas scalaire seulement.
- Les fonctions sont écrites en C++ et choisies par leur nom.
- La dérivée doit être fournie pour Newton et Newton modifié.
- Le critère `||f(x)|| < tol` dépend de l'échelle de f ; pour une racine
  multiple, l'erreur sur x peut être bien plus grande que `tol`.

## Perspectives

Formules lues dans l'entrée avec dérivation symbolique (SymEngine), fonctions
données par un tableau de valeurs, méthodes de la sécante et de Halley,
déflation pour plusieurs racines.

## Utilisation d'un LLM

Tout le contenu de ce dossier (code, tests, exemples, fichiers de
construction et ce README) a été **généré avec Claude (Anthropic)**, à partir
de notre diagramme de classes, de remarques du TA et de la lecture de la
version existante du projet. À mettre à jour selon ce qui est réellement
repris, relu et modifié par nous.
