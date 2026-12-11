#ifndef __BISECTION_SOLVER__HH__
#define __BISECTION_SOLVER__HH__

/* -------------------------------------------------------------------------- */
#include "abstract_solver.hh"
#include "root_interval_operator.hh"
#include "midpoint_bisection_operator.hh"
#include <optional>

/**
 * @file bisection_solver.hh
 * @brief Bisection method on one interval, or on all one-root sub-intervals.
 */

/**
 * @brief Finds roots by repeatedly halving an interval where f changes sign.
 *
 * Without a second-derivative bound, it bisects [lower, upper] once and returns
 * at most one root. With a bound L on |f''|, it first uses the
 * RootIntervalOperator to split [lower, upper] into sub-intervals that each
 * contain exactly one root, and bisects each of them.
 *
 * @tparam T Floating-point type, float or double.
 */
template <typename T>
class BisectionSolver: public AbstractSolver<T>{

private:
  T lowerValue;                              ///< left end of the search interval
  T upperValue;                              ///< right end of the search interval
  RootIntervalOperator<T> intervalCheck;     ///< splits the interval into sub-intervals containing one root each
  MidpointBisectionOperator<T> &stepOp;      ///< computes the midpoint of an interval
  std::optional<T> secondDerivBound;         ///< bound L on |f''|; if set, search for all roots

public:
  /**
   * @brief Set up the bisection solver.
   * @param function         Function f.
   * @param lower            Left end of the interval.
   * @param upper            Right end of the interval.
   * @param intervalCheck    Operator that finds sub-intervals containing one root each.
   * @param stepOp           Operator that computes midpoints.
   * @param epsilon          Tolerance on |f(x)| and on the interval width.
   * @param secondDerivBound Optional bound on |f''| to search for multiple roots.
   * @throws std::invalid_argument If lowerValue >= upperValue.
   */
  BisectionSolver(const AbstractFunction<T>& function, T lower, T upper,
                  RootIntervalOperator<T> intervalCheck,
                  MidpointBisectionOperator<T> &stepOp,
                  float epsilon = 1e-08, std::optional<T> secondDerivBound = std::nullopt);

  /**
   * @brief Bisect every interval and collect the roots found.
   * @return One entry per root found; reachedTol is false if none was found.
   */
  Answer<T> solveEquation() override;

};

/* -------------------------------------------------------------------------- */
#endif //__BISECTION_SOLVER__HH__
