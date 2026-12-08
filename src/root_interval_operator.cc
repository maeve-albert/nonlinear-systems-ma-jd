#include "root_interval_operator.hh"
#include <cmath> // provide std::isfinite
#include <tuple>

/* -------------------------------------------------------------------------- */
template <typename T>
RootIntervalOperator<T>::RootIntervalOperator(T lowerValue, T upperValue)
    : lowerValue(lowerValue), upperValue(upperValue)
{
   // initializer list stored both vals, nothing to return
}



/* --------------------------------------------------------------------------- */
template <typename T>
std::tuple<bool, T, T> RootIntervalOperator<T>::evaluate(const AbstractFunction<T>& function, T epsilon, T L)
{ // L = bound on how large f''x can get anywhere in the interval, supplied by caller
    // check for invalid inputs before eval func

    // user may need to provide epsilon?
    // for now let epsilon = 0.05 float
    if (!std::isfinite(lowerValue) || !std::isfinite(upperValue) ||
        !std::isfinite(epsilon) || !std::isfinite(L) ||
        epsilon < 0.0f || L < T{0})
    {// check endp finite, 2 bounds finite AND NON NEGATIVE
        return std::make_tuple(false, lowerValue, upperValue);
        // return tuple w false flag
    }
    // check if values are finite numbers


    if (lowerValue > upperValue)
    {
        T temp = lowerValue;
        lowerValue = upperValue;
        upperValue = temp;
    }
    // swap points if in wrong order

    T fLower = function.evalValue(lowerValue);
    // eval f @ lower endp
    // lower val = x
    // fLower = y
    T fUpper = function.evalValue(upperValue);

    bool oppSigns = (fLower + epsilon < 0 && fUpper - epsilon > 0) ||
                          (fLower - epsilon > 0 && fUpper + epsilon < 0);
    // check if seigns are opp
    // check stay neg EVEN IF COMPUTATION OFF BY EPSILON
    // check highest possible val/ lowest poss val
    // epsilon is non neg so if flower + e <0 then so is flower
    // highest  possible flower = +, lowet pos

    if (!std::isfinite(fLower) || !std::isfinite(fUpper) || !oppSigns)
    {
        return std::make_tuple(false, lowerValue, upperValue);
    }
    // reject interval BEFORE check derivs

    T midpoint = (lowerValue + upperValue)/ T{2};
    T midpointDeriv = function.evalJacobian(midpoint);
    // get slope @ midpoint = centre of derivative range
    T margin = (L * ((upperValue - lowerValue)/ T{2})) + epsilon;
    // calc how far to widen range on either side
    // dist from midp * L bounds = how much slope can change over that distance
    // + epsilon for error in slope evals

    bool oneSidedDeriv = std::isfinite(midpointDeriv) && std::abs(midpointDeriv) > margin;
    // cjeck slope farther from 0 than it can move, margin = bound how far can go
    // check if slope stays strictly pos or neg over interval
    // lowest possibe slope = + = func always increase
    // highest possible slope = - = always decrease
    return std::make_tuple(oneSidedDeriv, lowerValue, upperValue);

    // check with bisec how call to get ALL ROOTS
}

template <typename T>
std::vector<std::tuple<T, T>> RootIntervalOperator<T>::findRootIntervals(const AbstractFunction<T>& function,
                                                T epsilon, T L,
                                                BisectionOperator<T>& midpointOperator) const
{
    const int maxSplits = 6;
    // how far look for root intervals
    // 6 splits = 2^6 intervals
    // macro?

    std::vector<std::tuple<T, T, int>> checkIntervals;
    // create empty list of intervals that need to be checked
    // each entry = tuple = lower endp, upper endp, how many more splits interval is allowed
    checkIntervals.push_back(std::make_tuple(lowerValue, upperValue, maxSplits));
    std::vector<std::tuple<T, T>> rootIntervals;

    // lower is a useable root
    if (std::isfinite(lowerValue) && function.evalValue(lowerValue) == T{0})
    {
        rootIntervals.push_back({lowerValue, lowerValue});
    }

    // they arent the same points and upper is a root
    if (upperValue != lowerValue && std::isfinite(upperValue) && function.evalValue(upperValue) == T{0})
    {
        rootIntervals.push_back({upperValue, upperValue});
    }


    for (int i = 0; i < checkIntervals.size(); i++)
    {
        std::tuple<T, T, int> interval = checkIntervals[i];
        // read current interval, entry at index i, copy into interval
        T lower = std::get<0>(interval);
        T upper = std::get<1>(interval);
        int intervalsLeft = std::get<2>(interval);

        RootIntervalOperator<T> check(lower, upper);
        // object of rootinterval operator
        std::tuple<bool, T, T> checkResult = check.evaluate(function, epsilon, L);
        // run int check and save 3 vals it returns

        if (std::get<0>(checkResult)) // read first ite, true if 1 root
        {
            rootIntervals.push_back({lower, upper});
            // add this pair of endpoints to the list
            // push_back adds new entry to end of vector
            continue;
        }

        if (intervalsLeft == 0)
        {
            continue;
            // leave interval if no splits left
        }

        T midpoint = midpointOperator.evaluate(function, std::make_tuple(lower, upper));

        if (!(lower < midpoint || midpoint < upper))
        {
            continue;
        }

        if (function.evalValue(midpoint) == T{0})
        { // save split point if it is a root itseld
            rootIntervals.push_back({midpoint, midpoint});
        }

        checkIntervals.push_back({lower, midpoint, intervalsLeft - 1});
        checkIntervals.push_back({midpoint, upper, intervalsLeft - 1});
        // couldnt confirm exactly 1 root in current interval
        // need to make interval of 2 halves to search close
        // add left and right halves for later checks
    }

    return rootIntervals;
    // return saved intervals


}



template class RootIntervalOperator<float>;
template class RootIntervalOperator<double>;



/* --------------------------------------------------------------------------- */


