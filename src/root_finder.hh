#ifndef __ROOT_FINDER__HH__
#define __ROOT_FINDER__HH__

/* -------------------------------------------------------------------------- */
#include <string>
#include <vector>
#include <memory> // for std::shared_ptr
#include <optional>
#include "abstract_function.hh"
#include "root_interval_operator.hh"
#include "midpoint_bisection_operator.hh"
#include "abstract_fixed_point_operator.hh"
#include "abstract_solver.hh"

/**
 * @file root_finder.hh
 * @brief Single entry point that builds and runs the chosen solver.
 */

/// Root-finding family to use.
enum class Method {
    Bisection,      ///< bisection on an interval
    FixedPoint,     ///< fixed-point iteration from a starting guess
};

/// Update rule for the fixed-point methods.
enum class Update {
    Picard,         ///< x - lambda * f(x)
    Newton,         ///< x - f(x) / f'(x)
    Chord           ///< secant step through the last two iterates
};

/**
 * @brief All user choices for a solve. Unset options take their defaults.
 *
 * Bisection needs lowerValue and upperValue. Fixed-point methods need
 * initialValue, and Chord also needs previousValue.
 *
 * @tparam T Floating-point type, float or double.
 */
template <typename T>
struct SolverOptions {
    std::optional<Method> method;                   ///< bisection or fixed-point
    std::optional<Update> update;                   ///< fixed-point -> picard, newton, or chord
    float epsilon = 1e-8;                           ///< tolerance
    // bisection options
    std::optional<T> lowerValue, upperValue;        ///< bisection interval
    std::optional<T> secondDerivBound;              ///< bound on |f''| to search for all roots
    // fixed-point options
    std::optional<bool> aitken;                     ///< accelerate the fixed-point methods
    std::optional<int> maxIter;                     ///< maximum iterations (default 500)
    std::optional<T> initialValue, previousValue;   ///< starting guess, second guess for chord
    std::optional<T> lambda;                        ///< Picard relaxation (default 1)
};

/**
 * @brief Validates the options, builds the operators and the solver, and runs it.
 *
 * Invalid combinations throw. Options that do not apply to the chosen method
 * are ignored and reported through getWarnings().
 *
 * @tparam T Floating-point type, float or double.
 */
template <typename T>
class RootFinder {

private:
  const AbstractFunction<T>& function;                                     ///< function to solve
  std::unique_ptr<RootIntervalOperator<T>> rootIntervalOp;                 ///< bisection: interval search
  std::unique_ptr<MidpointBisectionOperator<T>> bisectionOp;               ///< bisection: midpoint rule
  std::vector<std::unique_ptr<AbstractFixedPointOperator<T>>> fixedPointOp; ///< fixed-point operators (base, then Aitken)
  std::unique_ptr<AbstractSolver<T>> solver;                               ///< the solver that is run
  std::vector<std::string> warnings;                                       ///< ignored-option messages

public:
  /**
   * @brief Check the options and build the matching solver.
   * @param function Function f.
   * @param options  User choices.
   * @throws std::invalid_argument If a required option is missing or invalid.
   */
  RootFinder(const AbstractFunction<T>& function, const SolverOptions<T>& options);

  /**
   * @brief Run the solver.
   * @return Roots, iteration counts, whether the tolerance was reached, and the status.
   * @throws std::logic_error If no solver was built.
   */
  Answer<T> findRoots();

  /// @return Warnings about options that were ignored.
  const std::vector<std::string>& getWarnings() const;

};

/* -------------------------------------------------------------------------- */
#endif //__ROOT_FINDER__HH__
