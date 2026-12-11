#include "bisection_solver.hh"
#include <cmath>
#include <tuple>

/* -------------------------------------------------------------------------- */
// constructor
template <typename T>
BisectionSolver<T>::BisectionSolver(const AbstractFunction<T>& function, T lower, T upper,
                RootIntervalOperator<T> intervalCheck, MidpointBisectionOperator<T> &stepOp,
                float epsilon, std::optional<T> secondDerivBound) :
                AbstractSolver<T>(function, epsilon), // abstract solver must set function & epsilon
                lowerValue(lower),
                upperValue(upper),
                intervalCheck(intervalCheck),
                stepOp(stepOp),
                secondDerivBound(secondDerivBound)
{ if (!(lower < upper)) {
        // don't let the user construct a solver with invalid input argument
        throw std::invalid_argument("'lowerValue' must be less than 'upperValue'.");
    }
}

/* -------------------------------------------------------------------------- */
// helper
// this function solves 1 interval and returns a tuple of (success, root, midpoint steps)
template <typename T>
std::tuple<bool, T, int> findRootInInterval(const AbstractFunction<T>& function,
                                       MidpointBisectionOperator<T>& midpointOperator,
                                       T lowerValue, T upperValue, T epsilon)
{
    // require finite and ordered endpoints, tolerance check if user chooses tolerance
    if (!std::isfinite(lowerValue) || !std::isfinite(upperValue)
        || !std::isfinite(epsilon) || lowerValue > upperValue || epsilon <= T{0})
    {
        return std::make_tuple(false, T{0}, 0);
    }


    const T xMargin = epsilon;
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
        T midpoint = midpointOperator.evaluate(std::make_tuple(lowerValue, upperValue));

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
        // if current interval = narrow enough, return midpoint as approx root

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

/* -------------------------------------------------------------------------- */
// bisection solver
template <typename T>
Answer<T> BisectionSolver<T>::solveEquation()
{
    // which intervals to bisect: all one-root sub-intervals if a bound on |f''| is given,
    // otherwise just [lower, upper]
    std::vector<std::tuple<T, T>> intervals;
    if (secondDerivBound) {
        intervals = intervalCheck.findRootIntervals(this->function, this->epsilon,
                                                    *secondDerivBound, stepOp);
    } else {
        intervals.push_back(std::make_tuple(lowerValue, upperValue));
    }

    Answer<T> answer{{}, {}, false, Status::Inconclusive};
    for (const auto& interval : intervals) {
        auto result = findRootInInterval<T>(this->function, stepOp,
                                            std::get<0>(interval), std::get<1>(interval), this->epsilon);
        if (std::get<0>(result)) {
            answer.roots.push_back(std::get<1>(result));
            answer.numIter.push_back(std::get<2>(result));
            answer.reachedTol = true;
            answer.convergenceStatus = Status::Converging;
        }
    }
    return answer;
}

/* --------------------------------------------------------------------------- */
template class BisectionSolver<float>;
template class BisectionSolver<double>;


