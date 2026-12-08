#ifndef __MIDPOINT_BISECTION_OPERATOR__HH__
#define __MIDPOINT_BISECTION_OPERATOR__HH__

/* -------------------------------------------------------------------------- */
#include "bisection_operator.hh"
#include <tuple>

template <typename T>
class MidpointBisectionOperator: public BisectionOperator<T>{

  /* ------------------------------------------------------------------------ */
  /* Constructors/Destructors                                                 */
  /* ------------------------------------------------------------------------ */

public:
  MidpointBisectionOperator(); // constructor to create operator

  T evaluate(const AbstractFunction<T>& function, std::tuple<T, T> currentInterval) override;
  // T make return type = same as input type
  // equn passed by reference
  // give eval access to func already exist
  // equn type = AbstractFunction<T>
  // input tuple of 2 T, T has to be same type here
  // pass in end points
  // first val = lower end p
  // return 1 midpoint from 2 point interval
  // override
};

/* -------------------------------------------------------------------------- */
#endif //__MIDPOINT_BISECTION_OPERATOR__HH__
