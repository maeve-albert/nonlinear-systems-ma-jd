#ifndef __ABSTRACT_FUNCTION__HH__
#define __ABSTRACT_FUNCTION__HH__

/* -------------------------------------------------------------------------- */

#include <type_traits>

/**
 * @file abstract_function.hh
 * @brief Interface for a scalar function f: R -> R and its derivative.
 */

/**
 * @brief Abstract scalar function f(x) whose roots the solvers look for.
 *
 * Concrete functions (flat, power, sine, parsed) implement the value f(x)
 * and the derivative f'(x). The derivative is used by the root-interval
 * search of the bisection method and by Newton's method.
 *
 * @tparam T Floating-point type, float or double.
 */
template <typename T>
class AbstractFunction{

  // Verify that the templated type is valid.
  static_assert(std::is_same<T, float>::value || std::is_same<T, double>::value, "Templated type must be float or double.");

public:
  /// Virtual destructor so derived functions are destroyed correctly.
  virtual ~AbstractFunction() = default;

  /**
   * @brief Evaluate the function.
   * @param x Point at which to evaluate.
   * @return f(x).
   */
  virtual T evalValue(T x) const = 0;

  /**
   * @brief Evaluate the derivative (the 1x1 Jacobian).
   * @param x Point at which to evaluate.
   * @return f'(x).
   */
  virtual T evalJacobian(T x) const = 0;

};

/* -------------------------------------------------------------------------- */
#endif //__ABSTRACT_FUNCTION__HH__
