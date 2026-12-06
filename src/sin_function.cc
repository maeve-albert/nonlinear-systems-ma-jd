#include <cmath>
#include "sin_function.hh"

template <typename T>
SinFunction<T>::SinFunction(T coefficientValue, T frequencyValue, T shiftValue, T interceptValue) :
    coefficient(coefficientValue),
    frequency(frequencyValue),
    shift(shiftValue),
    intercept(interceptValue)
{}


/* --------------------------------------------------------------------------- */
template <typename T>
T SinFunction<T>::evalValue(T x) const{
    return coefficient * std::sin(frequency * (x - shift)) + intercept;
}

/* -------------------------------------------------------------------------- */
template <typename T>
T SinFunction<T>::evalJacobian(T x) const{
    return coefficient * frequency * std::cos(frequency * (x - shift));
}



/* --------------------------------------------------------------------------- */
template class SinFunction<float>;
template class SinFunction<double>;

