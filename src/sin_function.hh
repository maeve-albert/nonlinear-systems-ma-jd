#ifndef __SIN_FUNCTION__HH__
#define __SIN_FUNCTION__HH__

/* -------------------------------------------------------------------------- */
#include "abstract_function.hh"

template <typename T>
class SinFunction: public AbstractFunction<T>{

private:
  // Members
  T coefficient;
  T frequency;
  T shift;
  T intercept;

public:
  // Constructors/Destructors
  explicit SinFunction(T coefficientValue = 1, T frequencyValue = 1, T shiftValue = 0, T interceptValue = 0);
  // The default function is y=sin(x).

  // Methods
  T evalValue(T x) const override;
  T evalJacobian(T x) const override;

};

/* -------------------------------------------------------------------------- */
#endif //__SIN_FUNCTION__HH__
