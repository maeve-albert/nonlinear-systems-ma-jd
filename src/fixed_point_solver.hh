#ifndef __FIXED_POINT_SOLVER__HH__
#define __FIXED_POINT_SOLVER__HH__

/* -------------------------------------------------------------------------- */
#include "abstract_solver.hh"
#include "abstract_fixed_point_operator.hh"

/**
  * Documentation TODO
  */

template <typename T>
class FixedPointSolver: public AbstractSolver<T>{

  /* ------------------------------------------------------------------------ */
  /* Members                                                                  */
  /* ------------------------------------------------------------------------ */

private:

  //!Documentation TODO
  int maxIter;
  //!Documentation TODO
  T initialValue;
  //!Documentation TODO
  AbstractFixedPointOperator<T> stepOp;

  /* ------------------------------------------------------------------------ */
  /* Constructors/Destructors                                                 */
  /* ------------------------------------------------------------------------ */

public:

  //! Documentation TODO
  FixedPointSolver(AbstractFunction<T>& function, T initialValue, AbstractFixedPointOperator<T> stepOp, float epsilon, int maxIter);

  /* ------------------------------------------------------------------------ */
  /* Methods                                                                  */
  /* ------------------------------------------------------------------------ */

public:

  //! Documentation TODO
  Answer<T> solveEquation() override;

};

/* -------------------------------------------------------------------------- */
#endif //__FIXED_POINT_SOLVER__HH__
