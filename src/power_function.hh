#ifndef __POWER_FUNCTION__HH__
#define __POWER_FUNCTION__HH__

/* -------------------------------------------------------------------------- */
#include "abstract_function.hh"

/**
 * @file power_function.hh
 * @brief Power function f(x) = a * x^n + c.
 */

/**
 * @brief Power function f(x) = coefficient * x^exponent + intercept.
 *
 * @tparam T Floating-point type, float or double.
 */
template <typename T>
class PowerFunction: public AbstractFunction<T>{

private:
  T coefficient;    ///< factor a
  T exponent;       ///< power n
  T intercept;      ///< constant c

public:
  /**
   * @brief Create f(x) = coefficientValue * x^exponentValue + interceptValue.
   * @param coefficientValue Factor a.
   * @param exponentValue    Power n.
   * @param interceptValue   Constant c.
   */
  explicit PowerFunction(T coefficientValue = 1, T exponentValue = 2, T interceptValue = 0); // The default function is y=x^2.

  /**
   * @brief Evaluate the function.
   * @param x Point at which to evaluate.
   * @return a * x^n + c (NaN for x < 0 and non-integer n).
   */
  T evalValue(T x) const override;

  /**
   * @brief Evaluate the derivative.
   * @param x Point at which to evaluate.
   * @return a * n * x^(n-1).
   */
  T evalJacobian(T x) const override;

};

/* -------------------------------------------------------------------------- */
#endif //__POWER_FUNCTION__HH__
