#ifndef __ROOT_INTERVAL_OPERATOR__HH__
#define __ROOT_INTERVAL_OPERATOR__HH__

/* -------------------------------------------------------------------------- */

#include <tuple>
#include <vector>
#include "abstract_function.hh"
#include "midpoint_bisection_operator.hh"

/**
 * @file root_interval_operator.hh
 * @brief Finds sub-intervals that contain exactly one root.
 */

/**
 * @brief Splits an interval into sub-intervals that each contain exactly one root.
 *
 * An interval [a, b] is accepted when f(a) and f(b) have opposite signs and
 * f' cannot change sign on it. The second condition uses a bound L on |f''|:
 * if |f'(m)| > L (b - a) / 2 + epsilon at the midpoint m, then f is monotone
 * on [a, b]. Intervals that fail are split in half, up to 6 times.
 *
 * @tparam T Floating-point type, float or double.
 */
template <typename T>
class RootIntervalOperator{

private:

  T lowerValue;     ///< left end of the interval
  T upperValue;     ///< right end of the interval


public:
  /**
   * @brief Store the interval.
   * @param lowerValue Left end.
   * @param upperValue Right end.
   */
  RootIntervalOperator(T lowerValue, T upperValue);

  /**
   * @brief Check whether the stored interval contains exactly one root.
   * @param function Function f.
   * @param epsilon  Tolerance on function and derivative values.
   * @param L        Bound on |f''| over the interval.
   * @return (true if exactly one root is guaranteed, lower end, upper end).
   */
  std::tuple<bool, T, T> evaluate(const AbstractFunction<T>& function, T epsilon, T L);
// changed epsilon to type T or else have to cast anyway in function

  /**
   * @brief Find all one-root sub-intervals of the stored interval.
   *
   * A point where f is exactly 0 is returned as an interval with equal end points.
   *
   * @param function         Function f.
   * @param epsilon          Tolerance on function and derivative values.
   * @param L                Bound on |f''| over the interval.
   * @param midpointOperator Operator used to split intervals.
   * @return List of (lower, upper) pairs, one per root.
   */
  std::vector<std::tuple<T, T>> findRootIntervals(const AbstractFunction<T>& function,
                                                  T epsilon, T L,
                                                  MidpointBisectionOperator<T>& midpointOperator) const;

};

/* -------------------------------------------------------------------------- */
#endif //__ROOT_INTERVAL_OPERATOR__HH__
