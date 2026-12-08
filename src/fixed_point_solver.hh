#ifndef __FIXED_POINT_SOLVER__HH__
#define __FIXED_POINT_SOLVER__HH__

/* -------------------------------------------------------------------------- */
#include "abstract_solver.hh"
#include "abstract_fixed_point_operator.hh"

template <typename T>
class FixedPointSolver: public AbstractSolver<T>{

private:
  // Members
  T initialValue;
  AbstractFixedPointOperator<T>& stepOp;
  int maxIter;

public:

  // Constructors/Destructors
  FixedPointSolver(const AbstractFunction<T>& function, T initialValue, AbstractFixedPointOperator<T>& stepOp,
                   float epsilon = 1.0e-8, int maxIter = 500);

  // Methods
  Answer<T> solveEquation() override;

};

/* -------------------------------------------------------------------------- */
#endif //__FIXED_POINT_SOLVER__HH__
