#ifndef __ABSTRACT_SOLVER__HH__
#define __ABSTRACT_SOLVER__HH__

/* -------------------------------------------------------------------------- */
#include <vector>
#include "abstract_function.hh"

/**
 * @file abstract_solver.hh
 * @brief Common result types and the interface shared by all solvers.
 */

/**
 * @brief Trend of the step lengths |x_{k+1} - x_k| over the last iterations.
 */
enum class Status {
  Converging,       ///< step is decreasing
  Diverging,        ///< step is increasing
  Inconclusive,     ///< step neither decreasing nor increasing
};

/**
 * @brief Result returned by every solver.
 *
 * roots and numIter have the same length: numIter[i] is the number of
 * iterations used to find roots[i]. Bisection can return several roots,
 * the fixed-point methods return one.
 *
 * @tparam T Floating-point type, float or double.
 */
template <typename T>
struct Answer {
  std::vector<T> roots;         ///< roots (or last iterates)
  std::vector<int> numIter;     ///< iterations used for each root
  bool reachedTol;              ///< reached step < epsilon
  Status convergenceStatus;     ///< trend of the steps
};

/**
 * @brief Base class of all root-finding solvers.
 *
 * Stores the function to solve and the tolerance epsilon. Derived classes
 * implement solveEquation().
 *
 * @tparam T Floating-point type, float or double.
 */
template <typename T>
class AbstractSolver{

protected:
  const AbstractFunction<T>& function;  ///< function
  float epsilon;                        ///< tolerance, must be positive

public:
  /**
   * @brief Store the function and the tolerance.
   * @param function Function f.
   * @param epsilon  Tolerance, must be positive.
   * @throws std::invalid_argument If epsilon is not positive.
   */
  AbstractSolver(const AbstractFunction<T>& function, float epsilon = 1.0e-8);

  /// Virtual destructor so derived solvers are destroyed correctly.
  virtual ~AbstractSolver() = default;

  /**
   * @brief Run the solver.
   * @return The roots found, the iteration counts and the convergence status.
   */
  virtual Answer<T> solveEquation() = 0;

};

/* -------------------------------------------------------------------------- */
#endif //__ABSTRACT_SOLVER__HH__
