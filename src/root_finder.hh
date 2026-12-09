#ifndef __ROOT_FINDER__HH__
#define __ROOT_FINDER__HH__

/* -------------------------------------------------------------------------- */
#include <string>
#include <vector>
#include <memory>
#include "abstract_function.hh"
#include "abstract_fixed_point_operator.hh"
#include "abstract_solver.hh"

template <typename T>
struct SolverOptions {
    std::string method;           // "bisection", "picard", "newton", "chord"
    bool aitken = false;          // accelerate the fixed-point methods
    float epsilon = 1e-8;
    T lower = 0, upper = 0;       // bisection
    T initialValue = 0;           // fixed-point methods
    int maxIter = 500;
    T previousValue = 0;          // chord
    T lambda = 1;                 // picard
};

template <typename T>
class RootFinder {

private:
  // Members
  std::unique_ptr<AbstractFunction<T>> function;
  std::vector<std::unique_ptr<AbstractFixedPointOperator<T>>> operators;
  std::unique_ptr<AbstractSolver<T>> solver;

public:
  // Constructors/Destructors
  RootFinder(const std::string& functionString, const SolverOptions<T>& options);
  // Methods
  Answer<T> findRoots();
  void printRoots(const Answer<T>& answer) const;

};

/* -------------------------------------------------------------------------- */
#endif //__ROOT_FINDER__HH__
