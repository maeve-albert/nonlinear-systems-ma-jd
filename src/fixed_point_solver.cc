#include <cmath>
#include "fixed_point_solver.hh"

/* -------------------------------------------------------------------------- */
template <typename T>
FixedPointSolver<T>::FixedPointSolver(const AbstractFunction<T>& function, T initialValue, AbstractFixedPointOperator<T>& stepOp,
                                      float epsilon, int maxIter):
    AbstractSolver<T>(function, epsilon),  // abstract solver must set function & epsilon
    initialValue(initialValue),
    stepOp(stepOp),
    maxIter(maxIter)
{}

/* --------------------------------------------------------------------------- */
template <typename T>
Answer<T> FixedPointSolver<T>::solveEquation() {
    T prev = initialValue;
    T curr;
    for (int i = 0; i < maxIter; ++i) {
        curr = stepOp.evaluate(this->function, prev);
        if (std::abs(curr - prev) < this->epsilon) return Answer<T>{{curr}, {i + 1}, true};
        prev = curr;
    }
    return Answer<T>{{curr}, {maxIter}, false};
}

/* --------------------------------------------------------------------------- */
template class FixedPointSolver<float>;
template class FixedPointSolver<double>;

