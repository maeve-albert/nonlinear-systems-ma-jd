#include "chord_operator.hh"
#include <cmath>
#include <stdexcept>

/* -------------------------------------------------------------------------- */
// constructor
template <typename T>
ChordOperator<T>::ChordOperator(T value) :
    initialPreviousValue(value),
    previousValue(value)
{}

/* --------------------------------------------------------------------------- */
// override evaluate
template <typename T>
T ChordOperator<T>::evaluate(const AbstractFunction<T>& function, T current)
{
    const T currentFunc = function.evalValue(current);
    if (currentFunc == T{0}) return current;    // already on a root

    const T difference = current - previousValue;
    if (difference == T{0} || !std::isfinite(difference))
        throw std::domain_error("ChordOperator expects 2 distinct, finite guesses.");

    const T previousFunc = function.evalValue(previousValue);

    const T slope = (currentFunc - previousFunc) / difference;
    if (slope == T{0} || !std::isfinite(slope))
        throw std::domain_error("ChordOperator expects a nonzero, finite slope.");

    const T nextValue = current - currentFunc / slope;
    if (!std::isfinite(nextValue))
        throw std::domain_error("ChordOperator produced a non finite guess.");

    previousValue = current;   // remember for the next call
    return nextValue;
}

/* --------------------------------------------------------------------------- */
// needed if the same operator is reused
template <typename T>
void ChordOperator<T>::reset() {
    previousValue = initialPreviousValue;
}

/* --------------------------------------------------------------------------- */
template class ChordOperator<float>;
template class ChordOperator<double>;




