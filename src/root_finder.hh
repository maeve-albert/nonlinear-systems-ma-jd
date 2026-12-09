#ifndef __ROOT_FINDER__HH__
#define __ROOT_FINDER__HH__

/* -------------------------------------------------------------------------- */
#include <string>
#include <vector>
#include <memory>
#include <optional>
#include "abstract_function.hh"
#include "root_interval_operator.hh"
#include "midpoint_bisection_operator.hh"
#include "abstract_fixed_point_operator.hh"
#include "abstract_solver.hh"

enum class Method {
    Bisection,
    FixedPoint,
};

enum class Update {
    Picard,
    Newton,
    Chord
};

template <typename T>
struct SolverOptions {
    std::optional<Method> method;                   // bisection or fixed-point
    std::optional<Update> update;                   // fixed-point -> picard, newton, or chord
    float epsilon = 1e-8;
    // bisection options
    std::optional<T> lowerValue, upperValue;
    // fixed-point options
    std::optional<bool> aitken;                     // accelerate the fixed-point methods
    std::optional<int> maxIter;
    std::optional<T> initialValue, previousValue;
    std::optional<T> lambda;
};

template <typename T>
class RootFinder {

private:
  // Members
  const AbstractFunction<T>& function;
  std::unique_ptr<RootIntervalOperator<T>> rootIntervalOp;
  std::unique_ptr<MidpointBisectionOperator<T>> bisectionOp;
  std::vector<std::unique_ptr<AbstractFixedPointOperator<T>>> fixedPointOp;
  std::unique_ptr<AbstractSolver<T>> solver;
  std::vector<std::string> warnings;

public:
  // Constructors/Destructors
  RootFinder(AbstractFunction<T>& function, const SolverOptions<T>& options);
  // Methods
  Answer<T> findRoots();
  void printRoots(const Answer<T>& answer) const;
  const std::vector<std::string>& getWarnings() const;

};

/* -------------------------------------------------------------------------- */
#endif //__ROOT_FINDER__HH__
