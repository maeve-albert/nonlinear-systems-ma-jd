#ifndef __CHORD_SOLVER__HH__
#define __CHORD_SOLVER__HH__

/* -------------------------------------------------------------------------- */
#include "fixed_point_solver.hh"
#include "chord_operator.hh"

/**
  * Documentation TODO
  */

template <typename T>
class ChordSolver: public FixedPointSolver<T>{

  /* ------------------------------------------------------------------------ */
  /* Constructors/Destructors                                                 */
  /* ------------------------------------------------------------------------ */

public:

  //! Documentation TODO
  ChordSolver(AbstractFunction<T>& function, T initialValue, ChordOperator<T> stepOp, float epsilon, int maxIter);

  /* ------------------------------------------------------------------------ */
  /* Methods                                                                  */
  /* ------------------------------------------------------------------------ */

public:

  //! Documentation TODO
  Answer<T> solveEquation() override;

};

/* -------------------------------------------------------------------------- */
#endif //__CHORD_SOLVER__HH__
