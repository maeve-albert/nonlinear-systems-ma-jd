#ifndef __BISECTION_SOLVER__HH__
#define __BISECTION_SOLVER__HH__

/* -------------------------------------------------------------------------- */
#include "abstract_solver.hh"
#include "root_interval_operator.hh"
#include "bisection_operator.hh"

/**
  * Documentation TODO
  */


template <typename T>
class BisectionSolver: public AbstractSolver<T>{

  /* ------------------------------------------------------------------------ */
  /* Members                                                                  */
  /* ------------------------------------------------------------------------ */

private:

  //!Documentation TODO
  T lowerValue;
  //!Documentation TODO
  T upperValue;
  //!Documentation TODO
  RootIntervalOperator<T> intervalCheck;
  //!Documentation TODO
  BisectionOperator<T> stepOp;

  /* ------------------------------------------------------------------------ */
  /* Constructors/Destructors                                                 */
  /* ------------------------------------------------------------------------ */

public:

  //! Documentation TODO
  BisectionSolver(AbstractFunction<T>& function, T lowerValue, T upperValue, RootIntervalOperator<T> intervalCheck, BisectionOperator<T> stepOp, float epsilon);

  /* ------------------------------------------------------------------------ */
  /* Methods                                                                  */
  /* ------------------------------------------------------------------------ */

public:

  //! Documentation TODO
  Answer<T> solveEquation() override;

};

/* -------------------------------------------------------------------------- */
#endif //__BISECTION_SOLVER__HH__
