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

## Implemented Solvers
- Bisection method
- Fixed-point method
- Fixed point with aitken acceleration
- Newton method
- Chord method

## Required Parameters and Operations of the Solvers
- Bisection:
User prompt:
- `bisection`
An iterative method that repeatedly splits a provided interval in half
to approximate a root.
Necessary parameters from the user: 
The upper and lower points of an interval the user wants to search for 
a root in.
A tolerance called epsilon to define the acceptable margin of error 
when approximating a root. It is also used to determine when the 
solver should stop iterating, either when the answer is sufficiently 
close to 0 or the interval is sufficiently small.
Optional parameters:
A constraint L to define the maximum distance of the second derivative
from 0 within the interval.
This is required in order to find more than one root in the interval.

- Fixed-point:
The base iterative solver use by the Newton and Chord methods.
It approximates the root by repeatedly updating a starting guess.
User prompt:
`fixedpoint`
`picard`
Necessary parameters from the user:
A starting guess for the root, the closer it is to the real means less
iterations.
A tolerance called epsilon to define the acceptable margin of error 
when approximating a root.
The maximum number of iterations the solver is allowed to perform.
A constraint lambda to control the size of the step taken between 
successive approximations.
Optional parameters:
Aitken acceleration to improve the rate of convergence.

- Newton:
An iterative method that uses the value and derivative of the function 
at the current approximation to calculate the next, more accurate 
approximation of the root.
User prompt:
- `newton`
Necessary parameters from users:
A starting guess for the root, the closer it is to the real means less
iterations.
A tolerance called epsilon to define the acceptable margin of error
when approximating a root.
The maximum number of iterations the solver is allowed to perform.
A constraint lambda to control the size of the step taken between
successive approximations.
Optional parameters:
Aitken acceleration to improve the rate of convergence.

- Chord:
An iterative method that approximates the root in a similar manner to 
the newton but uses the slope of two successive guesses instead of
calculating the derivative of the function
User prompt:
- `chord`
Necessary parameters from users:
A starting guess for the root, the closer it is to the real means less
iterations.
A second starting guess that is not the same as the first.
A tolerance called epsilon to define the acceptable margin of error
when approximating a root.
The maximum number of iterations the solver is allowed to perform.
A constraint lambda to control the size of the step taken between
successive approximations.
Optional parameters:
Aitken acceleration to improve the rate of convergence.

- Aitken:
An acceleration operation on the fixed point, 
It can be applied to the fixed point method to accelerate the convergence 
of the iterations.
It uses three successive approximations od the root to calculate an
improved approximation.
There are no necessary or additional paraemters from the user. 
User prompt:
- `1` to enable.
- `0` to disable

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
Every member of the `Ansewr` struct is extracted and displayed ot the 
user through the command line.

### Execution Flow Diagram

```mermaid
flowchart TD
    A[user input] --> B[RegistryFunction]
    A --> C[RegistrySolver]
    A --> E[Solver parameters]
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
cmake..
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
Please enter a function and variable name: x^2-4 x
Please enter a root finding method: newton
Please enter an epsilon value: 1e-6
Please enter an initial guess: 3
Please enter the maximum number of iterations: 100
Do you want to use Aitken acceleration (1 = yes, 0 = no): 0

Root: 2
Number of iterations: 5
Status: Converging

```

## Dependencies for compilation and testing
- C++17 compatible compiler
- CMake 4.3 or later
- Symengine library
- Eigen3 library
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