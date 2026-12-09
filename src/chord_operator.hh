#ifndef __CHORD_OPERATOR__HH__
#define __CHORD_OPERATOR__HH__

/* -------------------------------------------------------------------------- */
#include "abstract_fixed_point_operator.hh"

template <typename T>
class ChordOperator: public AbstractFixedPointOperator<T>{

private:
  // Members
  T initialPreviousValue;
  T previousValue;

public:
  // Constructors/Destructors
  ChordOperator(T value);

  // Methods
  T evaluate(const AbstractFunction<T>& function, T current) override;

};

/* -------------------------------------------------------------------------- */
#endif //__CHORD_OPERATOR__HH__
