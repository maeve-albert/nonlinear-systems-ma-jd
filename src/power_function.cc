#include <cmath>
#include "power_function.hh"

/* -------------------------------------------------------------------------- */
template <typename T>
PowerFunction<T>::PowerFunction(T coefficientValue, T exponentValue, T interceptValue) :
    coefficient(coefficientValue),
    exponent(exponentValue),
    intercept(interceptValue)
{}


/* --------------------------------------------------------------------------- */
template <typename T>
T PowerFunction<T>::evalValue(T x) const{
    return coefficient * std::pow(x, exponent) + intercept;
}


/* -------------------------------------------------------------------------- */
template <typename T>
T PowerFunction<T>::evalJacobian(T x) const{
    return coefficient * exponent * std::pow(x, exponent - 1);
}


/* --------------------------------------------------------------------------- */
template class PowerFunction<float>;
template class PowerFunction<double>;

