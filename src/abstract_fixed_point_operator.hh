#ifndef __ABSTRACT_FIXED_POINT_OPERATOR__HH__
#define __ABSTRACT_FIXED_POINT_OPERATOR__HH__

/* -------------------------------------------------------------------------- */

#include "abstract_function.hh"

template <typename T>
class AbstractFixedPointOperator{

public:
  // Constructors/Destructors
  virtual ~AbstractFixedPointOperator() = default;

  // Methods
  virtual T evaluate(const AbstractFunction<T>& function, T current) = 0;

};

/* -------------------------------------------------------------------------- */
#endif //__ABSTRACT_FIXED_POINT_OPERATOR__HH__