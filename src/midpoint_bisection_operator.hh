#ifndef __MIDPOINT_BISECTION_OPERATOR__HH__
#define __MIDPOINT_BISECTION_OPERATOR__HH__

/* -------------------------------------------------------------------------- */
#include <tuple>

/**
 * @file midpoint_bisection_operator.hh
 * @brief Midpoint rule used by the bisection method.
 */

/**
 * @brief Computes the midpoint (a + b) / 2 of an interval [a, b].
 *
 * @tparam T Floating-point type, float or double.
 */
template <typename T>
class MidpointBisectionOperator {

  /* ------------------------------------------------------------------------ */
  /* Constructors/Destructors                                                 */
  /* ------------------------------------------------------------------------ */

public:
  /// Create the operator.
  MidpointBisectionOperator();

  /**
   * @brief Midpoint of an interval.
   * @param currentInterval Tuple (lower, upper) of the interval end points.
   * @return (lower + upper) / 2.
   */
  T evaluate(std::tuple<T, T> currentInterval) const;
};

/* -------------------------------------------------------------------------- */
#endif //__MIDPOINT_BISECTION_OPERATOR__HH__
