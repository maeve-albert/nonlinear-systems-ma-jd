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
// f(x) = a * x^n + cs
template <typename T>
T PowerFunction<T>::evalValue(T x) const{
    return coefficient * std::pow(x, exponent) + intercept;
}

/* -------------------------------------------------------------------------- */
// f'(x) = a * n * x^(n-1)
template <typename T>
T PowerFunction<T>::evalJacobian(T x) const{
    return coefficient * exponent * std::pow(x, exponent - 1);
}

/* --------------------------------------------------------------------------- */
template class PowerFunction<float>;
template class PowerFunction<double>;

