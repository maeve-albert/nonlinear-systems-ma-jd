#ifndef __BISECTION_SOLVER__HH__
#define __BISECTION_SOLVER__HH__

/* -------------------------------------------------------------------------- */
#include "abstract_solver.hh"
#include "root_interval_operator.hh"
#include "midpoint_bisection_operator.hh"

/**
  * Documentation TODO
  */


template <typename T>
class BisectionSolver: public AbstractSolver<T>{

  /* ------------------------------------------------------------------------ */
  /* Members                                                                  */
  /* ------------------------------------------------------------------------ */

private:
  T lowerValue;

  T upperValue;

  RootIntervalOperator<T> intervalCheck;

  MidpointBisectionOperator<T> &stepOp;


  /* ------------------------------------------------------------------------ */
  /* Constructors/Destructors                                                 */
  /* ------------------------------------------------------------------------ */

public:

  BisectionSolver(const AbstractFunction<T>& function, T lower, T upper,
                  RootIntervalOperator<T> intervalCheck, // gets endpoints in main
                  MidpointBisectionOperator<T> &stepOp, float epsilon);

  Answer<T> solveEquation() override;

  Answer<T> loopIntervals(T L);
  //

};

/* -------------------------------------------------------------------------- */
#endif //__BISECTION_SOLVER__HH__
