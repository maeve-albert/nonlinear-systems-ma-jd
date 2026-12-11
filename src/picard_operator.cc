#include <cmath>
#include "picard_operator.hh"

/* -------------------------------------------------------------------------- */
// constructor
template <typename T>
PicardOperator<T>::PicardOperator(T lambda) :
    lambda(lambda)
{}

/* --------------------------------------------------------------------------- */
// override evaluate
template <typename T>
T PicardOperator<T>::evaluate(const AbstractFunction<T>& function, T current) {
    // g(x) = x - lambda * f(x)
    const T g = current - lambda * function.evalValue(current); // evalValue will return a number of type T

    return g;
}

/* --------------------------------------------------------------------------- */
template class PicardOperator<float>;
template class PicardOperator<double>;





