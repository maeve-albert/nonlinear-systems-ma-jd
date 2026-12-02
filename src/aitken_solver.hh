#ifndef __AITKEN_SOLVER__HH__
#define __AITKEN_SOLVER__HH__

/* -------------------------------------------------------------------------- */
#include "fixed_point_solver.hh"

/**
  * Documentation TODO
  */

template <typename T>
class AitkenSolver: public FixedPointSolver<T>{


  /* ------------------------------------------------------------------------ */
  /* Members                                                                  */
  /* ------------------------------------------------------------------------ */

private:

  //!Documentation TODO
  std::vector<T> previousValue;

  /* ------------------------------------------------------------------------ */
  /* Constructors/Destructors                                                 */
  /* ------------------------------------------------------------------------ */

public:

  //! Documentation TODO
  AitkenSolver(AbstractFunction<T>& function, T initialValue, AbstractFixedPointOperator<T> stepOp, float epsilon, int maxIter);

  /* ------------------------------------------------------------------------ */
  /* Methods                                                                  */
  /* ------------------------------------------------------------------------ */

public:

  //! Documentation TODO
  Answer<T> solveEquation() override;

};

/* -------------------------------------------------------------------------- */
#endif //__AITKEN_SOLVER__HH__
