#ifndef __ABSTRACT_FIXED_POINT_OPERATOR__HH__
#define __ABSTRACT_FIXED_POINT_OPERATOR__HH__

/* -------------------------------------------------------------------------- */

#include "abstract_function.hh"

/**
 * @file abstract_fixed_point_operator.hh
 * @brief Interface for one step of a fixed-point iteration.
 */

/**
 * @brief Abstract update rule g for a fixed-point iteration x_{k+1} = g(x_k).
 *
 * Each operator (Picard, Newton, Chord, Aitken) defines its own g.
 * The FixedPointSolver calls evaluate() once per iteration until the step
 * |x_{k+1} - x_k| drops below the tolerance.
 *
 * @tparam T Floating-point type, float or double.
 */
template <typename T>
class AbstractFixedPointOperator{

public:
  /// Virtual destructor so derived operators are destroyed correctly.
  virtual ~AbstractFixedPointOperator() = default;

  /**
   * @brief Compute the next iterate x_{k+1} = g(x_k).
   *
   * @param function Function f.
   * @param current  Current iterate x_k.
   * @return The next iterate x_{k+1}.
   * @throws std::domain_error If the step cannot be computed.
   */
  virtual T evaluate(const AbstractFunction<T>& function, T current) = 0;

  /// @brief Restore the operator's starting state before a new solve. Does nothing by default.
  virtual void reset() {}

};

/* -------------------------------------------------------------------------- */
#endif //__ABSTRACT_FIXED_POINT_OPERATOR__HH__