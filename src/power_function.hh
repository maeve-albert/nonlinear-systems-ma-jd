#ifndef __POWER_FUNCTION__HH__
#define __POWER_FUNCTION__HH__

/* -------------------------------------------------------------------------- */
#include "abstract_function.hh"

template <typename T>
class PowerFunction: public AbstractFunction<T>{

private:
  //!Documentation TODO
  T coefficient;
  T exponent;
  T intercept;

public:
  // Constructors/Destructors
  explicit PowerFunction(T coefficientValue = 1, T exponentValue = 2, T interceptValue = 0); // The default function is y=x^2.

  // Methods
  T evalValue(T x) const override;
  T evalJacobian(T x) const override;

};

/* -------------------------------------------------------------------------- */
#endif //__POWER_FUNCTION__HH__
