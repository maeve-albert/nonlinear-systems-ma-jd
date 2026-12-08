#ifndef __FLAT_FUNCTION__HH__
#define __FLAT_FUNCTION__HH__

/* -------------------------------------------------------------------------- */
#include "abstract_function.hh"

template <typename T>
class FlatFunction: public AbstractFunction<T>{

private:
  // Members
  T intercept;

public:
  // Constructors/Destructors
  explicit FlatFunction(T interceptValue = 1); // The default function is y=1.

  // Methods
  T evalJacobian(T x) const override;
  T evalValue(T x) const override;

};

/* -------------------------------------------------------------------------- */
#endif //__FLAT_FUNCTION__HH__
