#ifndef __POWER_FUNCTION__HH__
#define __POWER_FUNCTION__HH__

/* -------------------------------------------------------------------------- */
#include "abstract_function.hh"

/**
  * Documentation TODO
  */

template <typename T>
class PowerFunction: public AbstractFunction<T>{
  /* ------------------------------------------------------------------------ */
  /* Members                                                                  */
  /* ------------------------------------------------------------------------ */

private:
  //!Documentation TODO
  T coefficient;
  T exponent;
  T intercept;

  /* ------------------------------------------------------------------------ */
  /* Constructors/Destructors                                                 */
  /* ------------------------------------------------------------------------ */

public:

  // The default function is y=x^2.
  explicit PowerFunction(T coefficientValue = 1, T exponentValue = 2, T interceptValue = 0);

  /* ------------------------------------------------------------------------ */
  /* Methods                                                                  */
  /* ------------------------------------------------------------------------ */

public:

  //! Documentation TODO
  T evalValue(T x) const override;
  //! Documentation TODO
  T evalJacobian(T x) const override;

};

/* -------------------------------------------------------------------------- */
#endif //__POWER_FUNCTION__HH__
