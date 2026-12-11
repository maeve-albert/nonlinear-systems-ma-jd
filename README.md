# Numerical methods for the solution of nonlinear equations

## Project Overview
This project implements several numerical methods to solve for the roots, 
when $f(x) = 0$, of simple to complex equations. 
The user is able to specify a function and the variable used by the 
function and select the numerical method to find the root.
The user can supply their own constraints and the necessary parameters for 
each method through a command line interface without the need to modify or 
recompile the code.
Methods like fixed point find one root while the bisection method can be 
used to find multiple roots.
The implementation uses an object-oriented approach with the use of abstract 
classes, inheritance and templates to encourage the reuse of code and 
easier expansion for further numerical methods.

## Class architecture

The code has three independent hierarchies. Each one is templated on the scalar type `T` (instantiated for `float` and `double`). A central `RootFinder` wires them together from a `SolverOptions` struct.

| Role | Abstract base | Concrete classes |
|---|---|---|
| Function to solve | `AbstractFunction<T>` (`evalValue`, `evalJacobian`) | `ParsedFunction` (SymEngine, user input), `PowerFunction`, `SinFunction`, `FlatFunction` |
| Solver | `AbstractSolver<T>` (`solveEquation()` returns `Answer<T>`) | `BisectionSolver`, `FixedPointSolver` |
| Fixed-point update x_{k+1} = g(x_k) | `AbstractFixedPointOperator<T>` (`evaluate`, `reset`) | `PicardOperator`, `NewtonOperator`, `ChordOperator`, `AitkenOperator` (wraps another operator) |
| Bisection helpers | | `RootIntervalOperator` (sign-change check), `MidpointBisectionOperator` |

User strings are mapped to objects by two registries. `RegistryFunction` turns the input expression into a `ParsedFunction`. `RegistrySolver` turns a method name into a `Method` and an `Update`.

**Design choices**
- Newton, Chord and Picard are *not* separate solvers. They are update operators plugged into a single `FixedPointSolver`, so the iteration loop, the stopping criteria and the convergence status are written once.
- Aitken acceleration wraps any operator, so it works with every fixed-point method.
- Every solver returns the same `Answer<T>` struct, so `main` can display results without worrying about which method ran.
- Solvers only see `AbstractFunction<T>`, so they work with parsed or hard-coded functions. 

**How to extend**
- *New fixed-point method*: subclass `AbstractFixedPointOperator<T>`, implement `evaluate`, add one entry to `updateMap` in `RegistrySolver`, and add a case in `RootFinder`.
- *New solver family*: subclass `AbstractSolver<T>`, implement `solveEquation()` returning `Answer<T>`, and register it in `RegistrySolver` and `RootFinder`.
- *New function type*: subclass `AbstractFunction<T>` and implement `evalValue` and `evalJacobian`.
- *Systems of equations*: `evalJacobian` is already named for the multidimensional case. Instantiating the templates with a vector type like Eigen should work.

## Implemented Solvers
- Bisection method
- Fixed-point methods (Picard, Newton, and Chord)
- Aitken acceleration on any fixed-point method

## Required Parameters and Operations of the Solvers
Every method first asks for the function, its variable, the method name and
a tolerance **epsilon**. Epsilon is the acceptable margin of error, and it is
also used in the stopping criteria. The remaining prompts depend on the method.

### Bisection
Method name: `bisection`

An iterative method that repeatedly splits an interval in half to approximate a root.

Prompts, in order:
1. Lower and upper bounds of the interval to search (`lower upper`).
2. Whether to search for multiple roots (`1` = yes, `0` = no).
3. Only if `1`: the bound **L** on the magnitude of the second derivative inside the interval. L is needed to find more than one root.

The solver stops when |f(x)| or the interval width falls below epsilon.

### Fixed-point (Picard)
Method names: `fixedpoint` or `picard`

The base iterative solver. Newton and Chord reuse it with a different update operator.
It approximates the root by repeatedly updating a starting guess.

Prompts, in order:
1. An initial guess. A closer guess needs fewer iterations.
2. The maximum number of iterations.
3. **lambda**, the relaxation factor that controls the step size between successive approximations. Only Picard / fixed-point asks for it.
4. Aitken acceleration (`1` = yes, `0` = no).

### Newton
Method name: `newton`

Uses the value and derivative of the function at the current approximation to compute the next one.

Prompts, in order:
1. An initial guess.
2. The maximum number of iterations.
3. Aitken acceleration (`1` = yes, `0` = no).

### Chord
Method name: `chord`

Like Newton, but it replaces the derivative with the slope through two successive approximations.

Prompts, in order:
1. An initial guess.
2. The maximum number of iterations.
3. A second guess, which must differ from the first.
4. Aitken acceleration (`1` = yes, `0` = no).

### Aitken acceleration
Not a method on its own. It is an option of every fixed-point method (Picard, Newton, Chord).
It uses three successive approximations to extrapolate an improved one, which speeds up convergence.
It needs no extra parameters. Answer `1` to enable it or `0` to disable it.

## Project Execution (flow)
1. **Function input:** 
The user inputs a mathematical function and the variable it uses through 
the command line interface.

2. **Function parsing:**
The class `RegistryFunction` parses the function with the library 
SymEngine and maps the string into an 'AbstractFunction' object
that can be mathemathically operated on like with evalJacobian().

3. **Solver selection:** 
The user inputs the method they want to evaluate the function with.

4. **Method and update identification:**
The class `RegistrySolver` maps the input to the corresponding method of 
solving as well as an update method if necessary. This is because the 
Newton, Chord and Aitken are all children of the fixed point method and 
reuse the same iterative solver implementation.

5. **Parameter input and storage:**
The user inputs the parameters required by the selected method. 
These choices are saved in the structure `SolverOptions`. Optional 
parameters are also stored in here tp allow the same structure to be 
used across different methods.

6. **Solver and operator configuration:**
The function object and structure `SolverOptions` are passed into 
'Rootfinder'. This uses the selected parameters to construct the 
corresponding solver and operators.

7. **Warnings and parameter checks:**
Non-fatal errors that do not hinder the accuracy or execution of the 
methods identified during the configuration of the solver are 
displayed to the user.

8. **Root approximation:**
The method `findRoots()` of `RootFinder` calls the corresponding solver 
to perform its calculations. 
- Bisection: The solver searches the supplied interval for a change in 
sign between the two points, repeatedly splitting the interval it 
detects the sign change in. If the user wants to find multiple roots, 
the solver examines one branch of repeatedly searching intervals while
saving the other half of each split interval before searching them after
either finding a root or reaching the programme set cap on branch splits.
- Fixed-point: The solver repeatedly calls the selected update operator 
to calculate the next approximation based on the current and previous 
approximation. Aitken acceleration can also be applied if enabled by the 
user.

The iterations continue until a stopping condition is satisfied or an 
applicable computational limit is reached.

9. **Storage of results:**
The results are returned through the structure `Answer` which provides
a common format applicable for every solver.
The structure of `Answer` is 
    - The calculated root(s).
    - The number of iterations associated with each root found.
    - If the tolerance was reach ot not.
    - The convergence status.

10. **Displaying the results:**
Every member of the `Answer` struct is extracted and displayed ot the 
user through the command line.

### Execution Flow Diagram

```mermaid
flowchart TD
    A[user input] --> B[RegistryFunction]
    A --> C[RegistrySolver]
    A --> D[Solver parameters]
    B --> E[AbstractFunction]
    C --> F[SolverOptions]
    D --> F
    E --> G[RootFinder]
    F --> G
    G --> H[BisectionSolver]
    G --> I[FixedPoint Solver]
    H --> J[Root interval operator]
    H --> K[Midpoint operator]
    I --> L[Picard operator]
    I --> M[Newton operator]
    I --> N[Chord operator]
    I -. Optional .-> O[Aitken acceleration]
    H --> P[Answer]
    I --> P
    P --> Q[Display results]
```  

## How to run the program
To build and compile the program from the root directory:

```bash
mkdir -p build
cd build
cmake ..
make
```

To execute the program from the build directory:

```bash
./nonlinear_systems_ma_jd
```

### Command-line prompts
When the programme is executed, the useer is prompted to enter a function,
its variable and the root finding method they would like to use.

For example:

```text
Please enter a function: x^2-4
Please enter the variable: x
Please enter a root finding method: newton
Please enter an epsilon value: 1e-6
Please enter an initial guess: 3
Please enter the maximum number of iterations: 100
Do you want to use Aitken acceleration (1 = yes, 0 = no): 0

Root: 2
Number of iterations: 5
Status: Converging

```

## Documentation
Inline documentation uses Doxygen. Generate it from the root directory:

```bash
doxygen Doxyfile
```

Then open `html/index.html`.

## Dependencies for compilation and testing
- C++17 compatible compiler
- CMake 4.3 or later
- Symengine library
- CxxTest library

## Tests
The library CxxTest is used to validate the implementations of the solvers.

To list the registered CTest tests, run this command from the root 
directory:

```bash
ctest -N
```

To execute the tests after compilation, run this command from the 
root directory:

```bash
ctest --ouput-on-failure
```

## Limitations and future prospects
- The current implementation only accepts single variable functions.
- This implementation is limited to single dimension, nonlinear equations.
The classes are structured to allow future expansion with multidimensional 
systems of nonlinear equations.
- Most methods can only find one root per execution.
- There are constraints on iterations meaning a root may never be returned.
- The tolerances and bounds provided by the user are not checked to see if 
they are mathematically appropriate.
- Rounding can cause calculated root inaccuracy.