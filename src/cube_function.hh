#ifndef __CUBE_FUNCTION__HH__
#define __CUBE_FUNCTION__HH__

/* -------------------------------------------------------------------------- */
#include "abstract_function.hh"

/**
  * Documentation TODO
  */

template <typename T>
class CubeFunction: public AbstractFunction<T>{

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
#endif //__CUBE_FUNCTION__HH__
