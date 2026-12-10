#ifndef __NEWTON_OPERATOR__HH__
#define __NEWTON_OPERATOR__HH__

/* -------------------------------------------------------------------------- */
#include "abstract_fixed_point_operator.hh"

/**
 * @file newton_operator.hh
 * @brief Newton's update rule.
 */

/**
 * @brief Newton's method: x_{k+1} = x_k - f(x_k) / f'(x_k).
 *
 * Converges quadratically near a simple root. Uses the derivative given by
 * AbstractFunction::evalJacobian().
 *
 * @tparam T Floating-point type, float or double.
 */
template <typename T>
class NewtonOperator: public AbstractFixedPointOperator<T> {

public:
  /// Create the operator.
  NewtonOperator();

  /**
   * @brief Compute one Newton step.
   * @param f       Function f.
   * @param current Current iterate x_k.
   * @return The next iterate x_{k+1}, or x_k if f(x_k) = 0.
   * @throws std::domain_error If f'(x_k) is zero or not finite, or the
   *         next iterate is not finite.
   */
  T evaluate(const AbstractFunction<T>& f, T current) override;

};

/* -------------------------------------------------------------------------- */
#endif //__NEWTON_OPERATOR__HH__
