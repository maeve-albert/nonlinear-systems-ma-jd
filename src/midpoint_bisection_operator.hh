#ifndef __MIDPOINT_BISECTION_OPERATOR__HH__
#define __MIDPOINT_BISECTION_OPERATOR__HH__

/* -------------------------------------------------------------------------- */
#include "bisection_operator.hh"

/**
  * Documentation TODO
  */

template <typename T>
class MidpointBisectionOperator: public BisectionOperator<T>{

  /* ------------------------------------------------------------------------ */
  /* Constructors/Destructors                                                 */
  /* ------------------------------------------------------------------------ */

public:

  //! Documentation TODO
  MidpointBisectionOperator();

  /* ------------------------------------------------------------------------ */
  /* Methods                                                                  */
  /* ------------------------------------------------------------------------ */

public:

  //! Documentation TODO
  T evaluate(AbstractFunction<T>& function, std::tuple<T, T> currentInterval) override;

};

/* -------------------------------------------------------------------------- */
#endif //__MIDPOINT_BISECTION_OPERATOR__HH__
