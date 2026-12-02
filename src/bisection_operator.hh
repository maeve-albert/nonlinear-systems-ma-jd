#ifndef __BISECTION_OPERATOR__HH__
#define __BISECTION_OPERATOR__HH__

/* -------------------------------------------------------------------------- */

#include <tuple>
#include "abstract_function.hh"

/**
  * Documentation TODO
  */

template <typename T>
class BisectionOperator{

  /* ------------------------------------------------------------------------ */
  /* Methods                                                                  */
  /* ------------------------------------------------------------------------ */

public:

  //! Documentation TODO
  virtual T evaluate(AbstractFunction<T>& function, std::tuple<T, T> currentInterval) = 0;

};

/* -------------------------------------------------------------------------- */
#endif //__BISECTION_OPERATOR__HH__
