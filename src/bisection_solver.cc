#include "bisection_solver.hh"
#include <cmath>
#include <functional>
#include <tuple>
#include <iostream>

/* -------------------------------------------------------------------------- */
template <typename T>
BisectionSolver<T>::BisectionSolver(const AbstractFunction<T>& function, T lower, T upper,
                RootIntervalOperator<T> intervalCheck,
                BisectionOperator<T> &stepOp, float epsilon)
                  :AbstractSolver<T>(function, epsilon), intervalCheck(intervalCheck),
                   stepOp(stepOp)
{
    lowerValue = lower;
    upperValue = upper;
}

// solve 1 interval and return tuple of success, root, midpoint steps
template <typename T>
std::tuple<bool, T, int> findRootInInterval(const AbstractFunction<T>& function,
                                       BisectionOperator<T>& midpointOperator,
                                       T lowerValue, T upperValue, T epsilon)
{
    // require finite and ordered endpoints, tolerance check if user chooses tolerance
    if (!std::isfinite(lowerValue) || !std::isfinite(upperValue)
        || !std::isfinite(epsilon) || lowerValue > upperValue || epsilon <= T{0})
    {
        return std::make_tuple(false, T{0}, 0);
    }

    // width of start interval
    T initialInterval = upperValue - lowerValue;
    // stop once width drops below 1/1000 of OG width
    const T xMargin = initialInterval/ T{1000};
    T fLower = function.evalValue(lowerValue);
    T fUpper = function.evalValue(upperValue);

    if (!std::isfinite(fLower) || !std::isfinite(fUpper))
    {
        return std::make_tuple(false, T{0}, 0);
    }

    // check flower/ fupper lies between -epsilon->epsilon range = accept as approx root
    if (fLower > -epsilon  && fLower < epsilon)
    {
        return std::make_tuple(true, lowerValue, 0);
    }

    if (fUpper > -epsilon  && fUpper < epsilon)
    {
        return std::make_tuple(true, upperValue, 0);
    }

    // flag if start points are +/-
    const bool negativeLower = fLower < T{0};
    const bool negativeUpper = fUpper < T{0};

    // if no change in sign between 2 points
    if (negativeLower == negativeUpper)
    {
        return std::make_tuple(false, T{0}, 0);
    }

    // count midpoint steps
    int iterations = 0;
    while (1)
    {
        iterations++;
        // pass current endpoints into midpoint operator
        T midpoint = midpointOperator.evaluate(function,
            std::make_tuple(lowerValue,upperValue));

        // check if midpoint is usable, doesnt let NAN through, skip midpoint if not inside interval
        if (!(lowerValue <= midpoint && midpoint <= upperValue))
        {
            return std::make_tuple(false, T{0}, iterations);
        }

        // eval func @ midpoint
        T fMidpoint = function.evalValue(midpoint);
        if (!std::isfinite(fMidpoint))
        {
            return std::make_tuple(false, T{0}, iterations);
        }

        // if midpoint close enough to 0, accept as approx root
        if (fMidpoint > -epsilon && fMidpoint < epsilon)
        {
            return std::make_tuple(true, midpoint, iterations);
        }

        // accept midpoint as root if interval now too narrow
        if (upperValue - lowerValue < xMargin)
        {
            return std::make_tuple(true, midpoint, iterations);
        }
        // if current interval = narrow enough, retunr midpoint as approx root

        // check if rounding made midpoint on an endpoint = no longer can shrink interval
        if (midpoint == lowerValue || midpoint == upperValue)
        {
            return std::make_tuple(false, T{0}, iterations);
        }

        // read sign of function @ midpoint to decide which side of interval to keep
        bool negativeMidpoint = fMidpoint < 0;
        // if have mid and lower have same sign, sign change = between upper and midpoint
        // keep upper, reset lower to midpoint
        if (negativeMidpoint == negativeLower)
        {
            lowerValue = midpoint;
        }
        else
        {
            upperValue = midpoint;
        }
    }
}

// bisection solver to solve 1 interval that has 1 root
template <typename T>
Answer<T> BisectionSolver<T>::solveEquation()
{
    // return if find root in interval
    std::tuple<bool, T, int> result = findRootInInterval<T>(AbstractSolver<T>::function,
        stepOp, lowerValue, upperValue, AbstractSolver<T>::epsilon);

    bool rootFound = std::get<0>(result);

    if (rootFound)
    {
        T root = std::get<1>(result);
        int iterations = std::get<2>(result);
        // return 1 root and its matching iteration count
        return Answer<T>{{root}, {iterations}, true};
    }

    // return empty vector when solve fails
    return Answer<T>{{}, {}, false};
}

// use L (bound check how much slope can vary)  to bind f''x over start interval
template <typename T>
Answer<T> BisectionSolver<T>::loopIntervals(T L)
{
    // return list of endpoint pairs for solver to work on, each entry holds a lower and upper endpoint
    std::vector<std::tuple<T, T>> rootIntervals =
        intervalCheck.findRootIntervals(AbstractSolver<T>::function,
            AbstractSolver<T>::epsilon, L, stepOp);

    // create answer to be filled as find roots, init to no roots or counts
    // to be changed when implement proper convergence
    Answer<T> answer{{}, {}, false};

    // visit each root in vector
    for (int i = 0; i < rootIntervals.size(); i++)
    {
        // read endpoint pair @ index
        std::tuple<T, T> interval = rootIntervals.at(i);
        T lower = std::get<0>(interval);
        T upper = std::get<1>(interval);

        // check if root in smaller interval
        RootIntervalOperator<T> intervalCheck(lower, upper);
        // solver for this small interval
        BisectionSolver<T> solver(AbstractSolver<T>::function,
            lower, upper, intervalCheck, stepOp, AbstractSolver<T>::epsilon);

        // run bisection and store result of this 1 interval
        Answer<T> intervalAnswer = solver.solveEquation();
        if (intervalAnswer.convergence)
        {
            answer.roots.push_back(intervalAnswer.roots[0]);
            answer.convergence = true;
            answer.numIter.push_back(intervalAnswer.numIter[0]);
        }

    }

    // return roots found and iteration counts
    return answer;

}


template class BisectionSolver<float>;
template class BisectionSolver<double>;

/* --------------------------------------------------------------------------- */


