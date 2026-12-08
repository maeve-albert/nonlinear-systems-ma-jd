#ifndef __PICARD_OPERATOR__HH__
#define __PICARD_OPERATOR__HH__

/* -------------------------------------------------------------------------- */
#include "abstract_fixed_point_operator.hh"

template <typename T>
class PicardOperator: public AbstractFixedPointOperator<T> {

private:
  // Members
  T lambda;

public:
  // Constructors/Destructors
  PicardOperator(T lambda = 1);

  // Methods
  T evaluate(const AbstractFunction<T>& function, T current) override;

};

/* -------------------------------------------------------------------------- */
#endif //__PICARD_OPERATOR__HH__
