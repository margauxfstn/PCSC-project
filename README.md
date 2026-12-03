# Project 3: non-linear systems

> Draft to be reviewed and adapted before submission.

Solve **f(x) = 0** for f : R^n -> R^m.

## Compilation

A C++20 compiler and CMake are required. Eigen 3.4.0 is downloaded on the
first configuration if it is not installed.

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

Documentation: `doxygen Doxyfile`, then open `docs/html/index.html`.

## Usage

```bash
./build/solver examples/newton.cfg
```

The input file contains `key = value` lines (`#`: comment).

| Key | Methods | Meaning | Default |
|---|---|---|---|
| `method` | all | `bisection`, `newton`, `modified_newton`, `chord`, `fixed_point`, `aitken` | |
| `function` | all | name of f | |
| `tol` | all | stop when \|\|f(x)\|\| < tol | `1e-10` |
| `max_iter` | all | maximum number of iterations | `100` |
| `a`, `b` | bisection, chord | interval | |
| `x0` | all except bisection | starting point (e.g. `1 0.5`) | |
| `phi` | fixed_point, aitken | iteration function | `x - f(x)` |
| `print_history` | all | `true` to print the iterates | `false` |

Functions: `x2_minus_2`, `x2_minus_2_no_derivative`, `x_minus_cos`, `cubic`,
`double_root`, `circle_line` (2 x 2 system). For `phi`: `cos`, `cubic_phi`.

Exit code: `0` converged, `1` input error, `2` did not converge.

## Program flow

read (`Config`) -> build (`makeFunction`, `SolverFactory`) ->
solve (`RootFinder::solve`) -> write (`ResultWriter`)

## Architecture

```
Function (abstract)              f(x), optional derivative
└── LambdaFunction

RootFinder (abstract)            solve(f), name()
└── IterativeRootFinder          loop, stopping criteria, failures
    ├── Bisection
    ├── Newton                   A delta = -f(x), A = f'(x_k)
    │   ├── ModifiedNewton       A = f'(x_0)
    │   └── Chord                A = (f(b) - f(a)) / (b - a)
    └── FixedPoint               x = phi(x)
        └── AitkenFixedPoint

Result, Config, SolverFactory, ResultWriter, makeFunction
```

## Design choices

- Vectors everywhere: the scalar case is n = m = 1.
- `RootFinder` does not assume an iterative method.
- The loop is written only once.
- Newton, modified Newton and chord differ only by `iterationMatrix()`.
- A method checks its requirements (derivative, dimensions) before computing.
- Invalid input: exception. Unsuccessful computation: `Status` in `Result`.

## Tests

- `bisection`: known root, reuse, failures, invalid input.
- `newton`: convergence orders (2 for Newton; 1 for modified Newton, chord
  and a double root), breakdowns, missing derivative, system.
- `fixed_point`: fixed point (order 1), Aitken, divergence, dimensions.
- `config`: reading, errors, factory.
- `example_*`: the program succeeds on every file in `examples/`.

## Known limitations

- Only one root is searched for; it depends on the starting point.
- The interface accepts m != n, but no method solves that case.
- Bisection, chord and Aitken: scalar case only.
- Functions are written in C++ and selected by name.
- The derivative must be provided for Newton and modified Newton.
- The criterion `||f(x)|| < tol` depends on the scale of f; for a multiple
  root, the error on x can be much larger than `tol`.

## Future work

Formulas read from the input with symbolic differentiation (SymEngine),
functions given by a table of values, secant and Halley methods, deflation
to find several roots.

## Use of an LLM

All the content of this folder (code, tests, examples, build files and this
README) was **generated with Claude (Anthropic)**, from our class diagram,
the TA's comments and a reading of the existing version of the project. To be
updated according to what we actually reuse, review and modify.
