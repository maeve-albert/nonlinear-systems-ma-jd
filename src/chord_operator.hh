#ifndef __CHORD_OPERATOR__HH__
#define __CHORD_OPERATOR__HH__

/* -------------------------------------------------------------------------- */
#include "abstract_fixed_point_operator.hh"

/**
 * @file chord_operator.hh
 * @brief Chord (secant) update rule.
 */

/**
 * @brief Chord method: Newton's step with the derivative replaced by a secant slope.
 *
 * \f[ x_{k+1} = x_k - f(x_k)\,\frac{x_k - x_{k-1}}{f(x_k) - f(x_{k-1})}. \f]
 * The operator remembers the previous iterate between calls, so it needs a
 * second starting guess.
 *
 * @tparam T Floating-point type, float or double.
 */
template <typename T>
class ChordOperator: public AbstractFixedPointOperator<T>{

private:
  T initialPreviousValue;   ///< second starting guess
  T previousValue;          ///< previous iterate x_{k-1}

public:
  /**
   * @brief Create the operator with a second starting guess.
   * @param value Second guess x_{-1}; must differ from the initial value.
   */
  ChordOperator(T value);

  /**
   * @brief Compute the next iterate from the secant through x_{k-1} and x_k.
   * @param function Function f.
   * @param current  Current iterate x_k.
   * @return The next iterate x_{k+1}, or x_k if f(x_k) = 0.
   * @throws std::domain_error If the two points coincide, the slope is zero,
   *         or the result is not finite.
   */
  T evaluate(const AbstractFunction<T>& function, T current) override;

  /// @brief Restore the second starting guess, so a new solve starts fresh.
  void reset() override;

};

/* -------------------------------------------------------------------------- */
#endif //__CHORD_OPERATOR__HH__
