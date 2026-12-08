#include "midpoint_bisection_operator.hh"
/* -------------------------------------------------------------------------- */
template <typename T>
MidpointBisectionOperator<T>::MidpointBisectionOperator(){

}



/* --------------------------------------------------------------------------- */
template <typename T>
T MidpointBisectionOperator<T>::evaluate(const AbstractFunction<T>& function, std::tuple<T, T> currentInterval)
{
    T lower = std::get<0>(currentInterval);
    T upper = std::get<1>(currentInterval);
    return ((upper + lower)/ T{2});
    // c++ 14 version

}

template class MidpointBisectionOperator<float>;
template class MidpointBisectionOperator<double>;
// two template versions
// avoid linker fail = explicit instantiation:
// lets solver find right compiled func when files linked
// tell compiler build once w T = float and once w T = double
// tell compiler to gen specific version of a class template


/* --------------------------------------------------------------------------- */


