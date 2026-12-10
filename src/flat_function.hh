#ifndef __FLAT_FUNCTION__HH__
#define __FLAT_FUNCTION__HH__

/* -------------------------------------------------------------------------- */
#include "abstract_function.hh"

/**
 * @file flat_function.hh
 * @brief Constant function f(x) = c.
 */

/**
 * @brief Constant function f(x) = intercept.
 *
 * Useful as a test case: with intercept != 0 there is no root, with
 * intercept = 0 every point is a root.
 *
 * @tparam T Floating-point type, float or double.
 */
template <typename T>
class FlatFunction: public AbstractFunction<T>{

private:
  T intercept;  ///< constant value c

public:
  /**
   * @brief Create f(x) = interceptValue.
   * @param interceptValue Constant value. The default function is y=1.
   */
  explicit FlatFunction(T interceptValue = 1); // The default function is y=1.

  /**
 * @brief Value of the constant.
 * @param x Point at which to evaluate (unused).
 * @return The intercept.
 */
  T evalValue(T x) const override;

  /**
   * @brief Derivative of a constant.
   * @param x Point at which to evaluate (unused).
   * @return Always 0.
   */
  T evalJacobian(T x) const override;

};

/* -------------------------------------------------------------------------- */
#endif //__FLAT_FUNCTION__HH__
