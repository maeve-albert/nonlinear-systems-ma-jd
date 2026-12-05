#ifndef __SIN_FUNCTION__HH__
#define __SIN_FUNCTION__HH__

/* -------------------------------------------------------------------------- */
#include "abstract_function.hh"

/**
  * Documentation TODO
  */

template <typename T>
class SinFunction: public AbstractFunction<T>{
  /* ------------------------------------------------------------------------ */
  /* Members                                                                  */
  /* ------------------------------------------------------------------------ */

private:
  //!Documentation TODO
  T coefficient;
  T frequency;
  T shift;
  T intercept;

  /* ------------------------------------------------------------------------ */
  /* Constructors/Destructors                                                 */
  /* ------------------------------------------------------------------------ */

public:

  // The default function is y=sin(x).
  explicit SinFunction(T coefficientValue = 1, T frequencyValue = 1, T shiftValue = 0, T interceptValue = 0);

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
#endif //__SIN_FUNCTION__HH__
