#include <cmath>
#include <stdexcept>
#include "fixed_point_solver.hh"

/* -------------------------------------------------------------------------- */
template <typename T>
FixedPointSolver<T>::FixedPointSolver(const AbstractFunction<T>& function, T initialValue, AbstractFixedPointOperator<T>& stepOp,
                                      float epsilon, int maxIter):
    AbstractSolver<T>(function, epsilon),  // abstract solver must set function & epsilon
    initialValue(initialValue),
    stepOp(stepOp),
    maxIter(maxIter)
{ if (maxIter < 1) {
    throw std::invalid_argument("maxIter must be at least 1.");
}
}


/* --------------------------------------------------------------------------- */
template <typename T>
Answer<T> FixedPointSolver<T>::solveEquation() {
    stepOp.reset();

    T prev = initialValue;
    T curr;
    T prevStep = 0;

    const int window = 3;
    int increasing = 0;
    int decreasing = 0;
    bool reachedTol = false;
    int numIter = 0;

    for (int i = 0; i < maxIter; ++i) {
        numIter = i + 1;

        curr = stepOp.evaluate(this->function, prev);
        // blew up to inf/nan (i.e., diverging)
        if (!std::isfinite(curr)) {
            increasing = window;
            break;
        }
        const T currStep = std::abs(curr - prev);

        if (i > 0) {
            if (currStep < prevStep)      { ++decreasing; increasing = 0; }
            else if (currStep > prevStep) { ++increasing;   decreasing = 0; }
            else                          { decreasing = increasing = 0; }
        }

        if (currStep < this->epsilon) {
            reachedTol = true;
            break;
        }

        prev = curr;
        prevStep = currStep;
    }

    Status convergenceStatus = Status::Inconclusive;
    if (decreasing >= window) {
        convergenceStatus = Status::Converging;
    } else if (increasing >= window) {
        convergenceStatus = Status::Diverging;
    }

    // root is the last finite value
    const T root = std::isfinite(curr) ? curr : prev;
    return Answer<T>{{curr}, {numIter}, reachedTol, convergenceStatus};
}

/* --------------------------------------------------------------------------- */
template class FixedPointSolver<float>;
template class FixedPointSolver<double>;

