#ifndef __ROOT_INTERVAL_OPERATOR__HH__
#define __ROOT_INTERVAL_OPERATOR__HH__

/* -------------------------------------------------------------------------- */

#include <tuple>
#include <vector>
#include "abstract_function.hh"
#include "bisection_operator.hh" // use midpoint operator

template <typename T>
class RootIntervalOperator{

private:

  T lowerValue;
  T upperValue;


public:
  RootIntervalOperator(T lowerValue, T upperValue);
  std::tuple<bool, T, T> evaluate(const AbstractFunction<T>& function, T epsilon, T L);
// changed epsilon to type T or else have to cast anyway in function

  std::vector<std::tuple<T, T>> findRootIntervals(const AbstractFunction<T>& function,
                                                  T epsilon, T L,
                                                  BisectionOperator<T>& midpointOperator) const;
  // method return pair of end points, lower,upper in a vector of all pairs it finds

};

/* -------------------------------------------------------------------------- */
#endif //__ROOT_INTERVAL_OPERATOR__HH__
