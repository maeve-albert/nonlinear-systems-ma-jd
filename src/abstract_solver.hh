#ifndef __ABSTRACT_SOLVER__HH__
#define __ABSTRACT_SOLVER__HH__

/* -------------------------------------------------------------------------- */
#include <vector>
#include "abstract_function.hh"

enum class Status {
  Converging,       // step is decreasing
  Diverging,        // step is increasing
  Inconclusive,     // step neither decreasing nor increasing
};

template <typename T>
struct Answer {
  std::vector<T> roots;
  std::vector<int> numIter;
  bool reachedTol;              // reached step < epsilon
  Status convergenceStatus;     // trend of the steps
};

template <typename T>
class AbstractSolver{

protected:
  // Members
  const AbstractFunction<T>& function;
  float epsilon;

public:
  // Constructors/Destructors
  AbstractSolver(const AbstractFunction<T>& function, float epsilon = 1.0e-8);
  virtual ~AbstractSolver() = default;

  // Methods
  virtual Answer<T> solveEquation() = 0;

};

/* -------------------------------------------------------------------------- */
#endif //__ABSTRACT_SOLVER__HH__
