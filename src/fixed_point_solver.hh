#ifndef __FIXED_POINT_SOLVER__HH__
#define __FIXED_POINT_SOLVER__HH__

/* -------------------------------------------------------------------------- */
#include "abstract_solver.hh"
#include "abstract_fixed_point_operator.hh"

/**
 * @file fixed_point_solver.hh
 * @brief Generic fixed-point iteration x_{k+1} = g(x_k).
 */

/**
 * @brief Iterates a fixed-point operator until the step is below epsilon.
 *
 * The update rule g is supplied as an operator (Picard, Newton, Chord or
 * Aitken), so the same loop serves all fixed-point methods. The solver stops
 * when |x_{k+1} - x_k| < epsilon, when maxIter is reached, or when an iterate
 * is no longer finite. The convergence status is Converging or Diverging if
 * the last three steps were shrinking or growing, otherwise Inconclusive.
 *
 * @tparam T Floating-point type, float or double.
 */
template <typename T>
class FixedPointSolver: public AbstractSolver<T>{

private:
  T initialValue;                           ///< starting guess x_0
  AbstractFixedPointOperator<T>& stepOp;    ///< update rule g
  int maxIter;                              ///< maximum number of iterations

public:

  /**
   * @brief Set up the fixed-point solver.
   * @param function     Function f.
   * @param initialValue Starting guess x_0.
   * @param stepOp       Update rule g.
   * @param epsilon      Tolerance on the step length.
   * @param maxIter      Maximum number of iterations.
   * @throws std::invalid_argument If maxIter is smaller than 1.
   */
  FixedPointSolver(const AbstractFunction<T>& function, T initialValue, AbstractFixedPointOperator<T>& stepOp,
                   float epsilon = 1.0e-8, int maxIter = 500);

  /**
   * @brief Run the iteration.
   * @return The last iterate, the number of iterations, whether the
   *         tolerance was reached, and the step trend.
   */
  Answer<T> solveEquation() override;

};

/* -------------------------------------------------------------------------- */
#endif //__FIXED_POINT_SOLVER__HH__
