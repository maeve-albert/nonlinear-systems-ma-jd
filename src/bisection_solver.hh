#ifndef __BISECTION_SOLVER__HH__
#define __BISECTION_SOLVER__HH__

/* -------------------------------------------------------------------------- */
#include "abstract_solver.hh"
#include "root_interval_operator.hh"
#include "midpoint_bisection_operator.hh"
#include <optional>

template <typename T>
class BisectionSolver: public AbstractSolver<T>{

private:
  // Members
  T lowerValue;
  T upperValue;
  RootIntervalOperator<T> intervalCheck;
  MidpointBisectionOperator<T> &stepOp;
  std::optional<T> secondDerivBound;

public:
  // Constructors/Destructors
  BisectionSolver(const AbstractFunction<T>& function, T lower, T upper,
                  RootIntervalOperator<T> intervalCheck, // gets endpoints in main
                  MidpointBisectionOperator<T> &stepOp,
                  float epsilon = 1e-08, std::optional<T> secondDerivBound = std::nullopt);
  // Methods
  Answer<T> solveEquation() override;

};

/* -------------------------------------------------------------------------- */
#endif //__BISECTION_SOLVER__HH__
