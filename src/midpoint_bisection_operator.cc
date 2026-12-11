#include "midpoint_bisection_operator.hh"

/* -------------------------------------------------------------------------- */
// constructor
template <typename T>
MidpointBisectionOperator<T>::MidpointBisectionOperator() {}

/* --------------------------------------------------------------------------- */
// override evaluate 
template <typename T>
T MidpointBisectionOperator<T>::evaluate(std::tuple<T, T> currentInterval) const {
    const auto [lower, upper] = currentInterval;
    // auto let compiler deduce types from currentInterval, unpack tuple

    return ((upper + lower)/ T{2});
    // return midp
    // need to match constant to template
}

/* --------------------------------------------------------------------------- */
template class MidpointBisectionOperator<float>;
template class MidpointBisectionOperator<double>;
// two template versions
// avoid linker fail = explicit instantiation:
// lets solver find right compiled func when files linked
// tell compiler build once w T = float and once w T = double
// tell compiler to gen specific version of a class template






