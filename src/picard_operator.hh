#ifndef __PICARD_OPERATOR__HH__
#define __PICARD_OPERATOR__HH__

/* -------------------------------------------------------------------------- */
#include "abstract_fixed_point_operator.hh"

/**
 * @file picard_operator.hh
 * @brief Picard (relaxed fixed-point) update rule.
 */

/**
 * @brief Picard iteration: x_{k+1} = x_k - lambda * f(x_k).
 *
 * Converges to a root r when |1 - lambda * f'(r)| < 1, so lambda must be
 * chosen to suit the function.
 *
 * @tparam T Floating-point type, float or double.
 */
template <typename T>
class PicardOperator: public AbstractFixedPointOperator<T> {

private:
  T lambda;     ///< relaxation parameter, nonzero

public:
  /**
   * @brief Create the operator.
   * @param lambda Relaxation parameter (default 1).
   */
  PicardOperator(T lambda = 1);

  /**
   * @brief Compute one Picard step.
   * @param function Function f.
   * @param current  Current iterate x_k.
   * @return x_k - lambda * f(x_k).
   */
  T evaluate(const AbstractFunction<T>& function, T current) override;

};

/* -------------------------------------------------------------------------- */
#endif //__PICARD_OPERATOR__HH__
