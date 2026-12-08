#include <cmath>
#include "picard_operator.hh"

/* -------------------------------------------------------------------------- */
template <typename T>
PicardOperator<T>::PicardOperator(T lambda) :
    lambda(lambda)
{}

/* --------------------------------------------------------------------------- */
template <typename T>
T PicardOperator<T>::evaluate(const AbstractFunction<T>& function, T current) {
    // g(x) = x - lambda * f(x)
    const T g = current - lambda * function.evalValue(current); // evalValue will return a number of type T

    return g;
}

/* --------------------------------------------------------------------------- */
template class PicardOperator<float>;
template class PicardOperator<double>;
// two template versions
// avoid linker fail = explicit instantiation:
// lets solver find right compiled func when files linked
// tell compiler build once w T = float and once w T = double
// tell compiler to gen specific version of a class template





