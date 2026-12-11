#include "root_interval_operator.hh"
#include <cmath>
#include <tuple>

/* -------------------------------------------------------------------------- */
// constructor
template <typename T>
RootIntervalOperator<T>::RootIntervalOperator(T lowerValue, T upperValue)
    : lowerValue(lowerValue), upperValue(upperValue)
{
   // initializer list stored both vals, nothing to return
}



/* --------------------------------------------------------------------------- */
// override evaluate
// L = bound on how large f''x can get anywhere in the interval, supplied by caller
template <typename T>
std::tuple<bool, T, T> RootIntervalOperator<T>::evaluate(const AbstractFunction<T>& function, T epsilon, T L)
{

    if (!std::isfinite(lowerValue) || !std::isfinite(upperValue) ||
        !std::isfinite(epsilon) || !std::isfinite(L) ||
        epsilon < 0.0f || L < T{0})
    {
        return std::make_tuple(false, lowerValue, upperValue);
    }

    // swap values if reversed order
    if (lowerValue > upperValue)
    {
        T temp = lowerValue;
        lowerValue = upperValue;
        upperValue = temp;
    }

    T fLower = function.evalValue(lowerValue);
    T fUpper = function.evalValue(upperValue);

    // opp signs
    // check that signs are neg/ + even if computation is off by epsilon
    // check highest possible val and lowest poss
    bool oppSigns = (fLower + epsilon < 0 && fUpper - epsilon > 0) ||
                          (fLower - epsilon > 0 && fUpper + epsilon < 0);

    if (!std::isfinite(fLower) || !std::isfinite(fUpper) || !oppSigns)
    {
        return std::make_tuple(false, lowerValue, upperValue);
    }

    T midpoint = (lowerValue + upperValue)/ T{2};
    // get slope @ midpoint = centre of derivative range
    T midpointDeriv = function.evalJacobian(midpoint);
    // calc how far to widen range on either side
    // dist from midp * L bounds = how much slope can change over that distance
    // + epsilon for error in slope evals
    T margin = (L * ((upperValue - lowerValue)/ T{2})) + epsilon;

    // check if slope farther from 0 than it can move, margin = bound how far can go
    // check if slope stays strictly pos or neg over interval
    // lowest possible slope = + = func always increase
    // highest possible slope = - = always decrease
    // if slope is farther right than can move = keep sign throughout interval
    // check slope stays on same side of 0 throughout int
    // check absolute distance of slope from 0 > margin = strictly +/ -
    // already checked endpoint vals have opp signs = at least  1 root
    // onesided derive = at most one root because function keep increase/decrease
    bool oneSidedDeriv = std::isfinite(midpointDeriv) && std::abs(midpointDeriv) > margin;
    return std::make_tuple(oneSidedDeriv, lowerValue, upperValue);
}

/* --------------------------------------------------------------------------- */
// find intervals that each contain 1 root within allowed num of splits
// exact root found = stored as pair of equal endpoints
template <typename T>
std::vector<std::tuple<T, T>> RootIntervalOperator<T>::findRootIntervals(const AbstractFunction<T>& function,
                                                                         T epsilon, T L,
                                                                         MidpointBisectionOperator<T>& midpointOperator) const
{
    // allow at most 6 splits along any path through search
    const int maxSplits = 6;


    // create empty list of intervals that need to be checked, endpoints and splits left
    std::vector<std::tuple<T, T, int>> checkIntervals;
    // add OG interval 1st
    checkIntervals.push_back(std::make_tuple(lowerValue, upperValue, maxSplits));
    // create empty list for intervals with roots that will be bisectioned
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


    for (std::size_t i = 0; i < checkIntervals.size(); i++)
    {
        // read current interval endps and intervals left, entry at index i, copy into interval
        std::tuple<T, T, int> interval = checkIntervals[i];
        T lower = std::get<0>(interval);
        T upper = std::get<1>(interval);
        int intervalsLeft = std::get<2>(interval);

        // check if current interval has exactly 1 root
        RootIntervalOperator<T> check(lower, upper);
        // save returned vals
        std::tuple<bool, T, T> checkResult = check.evaluate(function, epsilon, L);

        // check if first item flagged as 1 root = save interval
        if (std::get<0>(checkResult))
        {
            // add this pair of endpoints to the list
            // push_back adds new entry to end of vector
            rootIntervals.push_back({lower, upper});
            // back to next pass of for loop
            continue;
        }

        if (intervalsLeft == 0)
        {
            // leave interval if no splits left
            continue;
        }

        // splits left = need to split interval, calc midpoint for split
        T midpoint = midpointOperator.evaluate(std::make_tuple(lower, upper));

        // before split, check midpoint strictly within interval
        if (!(lower < midpoint && midpoint < upper)) {
            continue;
        }

        // save split point if it is a root itself
        if (function.evalValue(midpoint) == T{0})
        {
            rootIntervals.push_back({midpoint, midpoint});
        }

        // couldnt confirm exactly 1 root in current interval
        // need to make interval of 2 halves to search closer
        // add left and right halves for later checks
        checkIntervals.push_back({lower, midpoint, intervalsLeft - 1});
        checkIntervals.push_back({midpoint, upper, intervalsLeft - 1});

    }

    return rootIntervals;
    // return saved intervals
}

/* --------------------------------------------------------------------------- */
template class RootIntervalOperator<float>;
template class RootIntervalOperator<double>;



