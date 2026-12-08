#ifndef __BISECTION_OPERATOR__HH__
#define __BISECTION_OPERATOR__HH__

/* -------------------------------------------------------------------------- */

#include <tuple>
#include "abstract_function.hh"


template <typename T>
class BisectionOperator{
public:
  virtual T evaluate(const AbstractFunction<T>& function, std::tuple<T, T> currentInterval) = 0;
  virtual ~BisectionOperator() = default;
};

/* -------------------------------------------------------------------------- */
#endif //__BISECTION_OPERATOR__HH__
