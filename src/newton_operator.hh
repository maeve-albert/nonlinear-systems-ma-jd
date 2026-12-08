#ifndef __NEWTON_OPERATOR__HH__
#define __NEWTON_OPERATOR__HH__

/* -------------------------------------------------------------------------- */
#include "abstract_fixed_point_operator.hh"

template <typename T>
class NewtonOperator: public AbstractFixedPointOperator<T> {

public:
  // Constructors/Destructors
  NewtonOperator();

  // Methods
  T evaluate(const AbstractFunction<T>& f, T current) override;

};

/* -------------------------------------------------------------------------- */
#endif //__NEWTON_OPERATOR__HH__
