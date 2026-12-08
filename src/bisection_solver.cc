#include "bisection_solver.hh"
#include <cmath>
#include <functional>
#include <tuple>
#include <iostream>

/* -------------------------------------------------------------------------- */
template <typename T>
BisectionSolver<T>::BisectionSolver(const AbstractFunction<T>& function, T lower, T upper,
                RootIntervalOperator<T> intervalCheck, // gets endpoints in main
                BisectionOperator<T> &stepOp, float epsilon)
                  :AbstractSolver<T>(function, epsilon), intervalCheck(intervalCheck), // create private memmber with the endpoints
                   stepOp(stepOp) // pass reference to bisec operator
{ // call parent constructor and initializer list
    // init check w supplied check
    // bind stepop to exisiting midp op before constructer body runs
    lowerValue = lower;
    upperValue = upper;
    // ordinary nums = can be assigned in costructor body after members created
}


template <typename T>
std::tuple<bool, T, int> findRootInInterval(const AbstractFunction<T>& function,
                                       BisectionOperator<T>& midpointOperator,
                                       T lowerValue, T upperValue, T epsilon)
{

    if (!std::isfinite(lowerValue) || !std::isfinite(upperValue)
        || !std::isfinite(epsilon) || lowerValue > upperValue || epsilon <= T{0})
    {
        return std::make_tuple(false, T{0}, 0);
    }

    // xMargin = max width of interal that contains root
    // maxbasfunc = how close to 0 want func val to be before acceptinf guess as root
    T initialInterval = upperValue - lowerValue;
    const T xMargin = initialInterval/ T{1000}; // margin of width int stop when 1000th of og width

    T fLower = function.evalValue(lowerValue);
    // calc f(lowerval)
    T fUpper = function.evalValue(upperValue);
    // calc f(upperval)
    if (!std::isfinite(fLower) || !std::isfinite(fUpper))
    {
        return std::make_tuple(false, T{0}, 0);
    }

    if (fLower > -epsilon  && fLower < epsilon)
    {// check flower lies between -epsilon->epsilon
        return std::make_tuple(true, lowerValue, 0);
    }
    // if eval lower point give non finite val/ func close enough to 0 = exit
    // return lower val as the root
    // absolute value of f(low) is close enough to 0m return low
    if (fUpper > -epsilon  && fUpper < epsilon)
    {// check fupper lies between -epsilon->epsilon
        return std::make_tuple(true, upperValue, 0);
    }

    const bool negativeLower = fLower < T{0};
    // if flower = -, mark flag true
    // endps already checked against root tolerace
    // save sifn of flow to decide which half to keep during bisection
    const bool negativeUpper = fUpper < T{0};

    if (negativeLower == negativeUpper)
    {
        return std::make_tuple(false, T{0}, 0);
    }// if no change in sign between 2 points

    int iterations =0;
    while (1)
    {
        iterations++;
        T midpoint = midpointOperator.evaluate(function,
            std::make_tuple(lowerValue,upperValue));
        // pass endpoints into midpoint operator

        if (!(lowerValue <= midpoint && midpoint <= upperValue))
        { // check if midpoint is usable, doesnt let NAN through, skip midpoint if prove not inside interval
            return std::make_tuple(false, T{0}, iterations);
        }
        // 1. check if midpoint is finite
        // 2. check midpoint between the lower and upper interval

        T fMidpoint = function.evalValue(midpoint);
        // eval function w midpoint
        if (!std::isfinite(fMidpoint))
        {
            return std::make_tuple(false, T{0}, iterations);
        }

        if (fMidpoint > -epsilon && fMidpoint < epsilon)
        {
            return std::make_tuple(true, midpoint, iterations);
        }

        if (upperValue - lowerValue < xMargin)
        {
            return std::make_tuple(true, midpoint, iterations);
        }
        // if current interval = narrow enough, retunr midpoint as approx root


        if (midpoint == lowerValue || midpoint == upperValue)
        {
            return std::make_tuple(false, T{0}, iterations);
        }
        // ran out of room to shrink interval
        // rounding made midpoint equal to end point, not enough precision to continue

        bool negativeMidpoint = fMidpoint < 0;
        // decide which side of interval to keep
        // check sign of midpoint
        // if midpoint  = -, flag nagative true
        // dont invlude epislon, that was already checked if close enough to 0
        if (negativeMidpoint == negativeLower)
        { // if have same sign, sign change = between upper and midpoint
            // keep upper, reset lower to midpoint
            lowerValue = midpoint;
        }
        else
        {
            upperValue = midpoint;
        }
    }
}

template <typename T>
Answer<T> BisectionSolver<T>::solveEquation()
{
    std::tuple<bool, T, int> result = findRootInInterval<T>(AbstractSolver<T>::function, stepOp, lowerValue, upperValue, AbstractSolver<T>::epsilon);
    // return if found root in interval
    // helper evals function form abstract solver @ endpoints and midpoints


    bool rootFound = std::get<0>(result);
    // 1st tuple value = success flag

    int iterations = std::get<2>(result);

    if (rootFound)
    {
        T root = std::get<1>(result);
        // 2nd tuple value = approx root
        return Answer<T>{{root}, {iterations}, true};
        // return an Answer<T> and a roots vector
        // use {} to create vector of root contents
        // Answer = template holding convergence and std::vector<T> roots
        // return convergence true
    }

    return Answer<T>{{}, {}, false};
    // return convergence false and empty vec array
}

template <typename T>
Answer<T> BisectionSolver<T>::loopIntervals(T L) // use L (bound check how much slope can vary)  to bind f''x over start int
{
    std::vector<std::tuple<T, T>> rootIntervals =
        intervalCheck.findRootIntervals(AbstractSolver<T>::function,
            AbstractSolver<T>::epsilon, L, stepOp);
    // return list of endpoint pairs for solver to work on
    // store each root int as a tuple w lower and upper endps

    Answer<T> answer{{}, {}, false};
    // create answer to be filled as find roots, init to no roots or counts
    // to be changed when implement proper convergence

    for (int i = 0; i < rootIntervals.size(); i++)
    {// visit each root in vector
        std::tuple<T, T> interval = rootIntervals.at(i); // read endp pair @ index
        T lower = std::get<0>(interval);
        T upper = std::get<1>(interval);
        RootIntervalOperator<T> intervalCheck(lower, upper); // check if root in smaller interval
        BisectionSolver<T> solver(AbstractSolver<T>::function, // splver for this small interval
            lower, upper, intervalCheck, stepOp, AbstractSolver<T>::epsilon);

        Answer<T> intervalAnswer = solver.solveEquation(); // run bisection and store result
        if (intervalAnswer.convergence)
        {
            answer.roots.push_back(intervalAnswer.roots[0]);
            answer.convergence = true;
            answer.numIter.push_back(intervalAnswer.numIter[0]);
        }

    }

    return answer; // return roots found and iteraion counts

}


template class BisectionSolver<float>;
template class BisectionSolver<double>;

/* --------------------------------------------------------------------------- */


