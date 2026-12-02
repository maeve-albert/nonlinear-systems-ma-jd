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
  /* Methods                                                                  */
  /* ------------------------------------------------------------------------ */

public:

  //! Documentation TODO
  T evalJacobian(T x) const override;
  //! Documentation TODO
  T evalValue(T x) const override;

};

/* -------------------------------------------------------------------------- */
#endif //__SIN_FUNCTION__HH__
