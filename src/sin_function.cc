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
// f(x) = a * sin(w (x - s)) + c
template <typename T>
T SinFunction<T>::evalValue(T x) const{
    return coefficient * std::sin(frequency * (x - shift)) + intercept;
}

/* -------------------------------------------------------------------------- */
// f'(x) = a * w * cos(w (x - s))
template <typename T>
T SinFunction<T>::evalJacobian(T x) const{
    return coefficient * frequency * std::cos(frequency * (x - shift));
}

/* --------------------------------------------------------------------------- */
template class SinFunction<float>;
template class SinFunction<double>;

