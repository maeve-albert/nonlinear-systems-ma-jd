#ifndef __ABSTRACT_FIXED_POINT_OPERATOR__HH__
#define __ABSTRACT_FIXED_POINT_OPERATOR__HH__

/* -------------------------------------------------------------------------- */

#include <vector>
#include "abstract_function.hh"

template <typename T>
class AbstractFixedPointOperator{

public:
  virtual std::vector<T> evaluate(AbstractFunction<T>& function, std::vector<T> current) = 0;
  virtual ~AbstractFixedPointOperator(){} // destructor w empty body
};

/* -------------------------------------------------------------------------- */
#endif //__ABSTRACT_FIXED_POINT_OPERATOR__HH__
