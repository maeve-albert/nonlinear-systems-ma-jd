#include "chord_operator.hh"
#include <cmath>
#include <stdexcept>
/* -------------------------------------------------------------------------- */
template <typename T>
ChordOperator<T>::ChordOperator(AbstractFunction<T>& function, std::vector<T> initialValue)
    : initialValue(initialValue)
{

}



/* --------------------------------------------------------------------------- */
template <typename T>
std::vector<T>  ChordOperator<T>::evaluate(AbstractFunction<T>& function, std::vector<T> current)
{
    if (current.size() != 1 && current.size() != 2)
    {
        throw std::invalid_argument("ChordOperator expects 1 or 2 guesses");
    }

    if (current.size() == 1 && initialValue.empty()) // operator receive 1 guess while have no previous guess saved
    {
        throw std::invalid_argument("ChordOperator expects a previous guess");
    }

    const T previousValue = current.size() == 1 ? initialValue[0] : current[0];
    // if current has 1 element, use previous saved guess, ptherwise just use first element of current


    const T currentValue = current[current.size() - 1]; // last index
    const T difference = currentValue - previousValue;

    if (difference == T(0) || !std::isfinite(difference))
    {
        throw std::domain_error("ChordOperator expects 2 distinct, finite guesses");
    }

    const T previousFunc = function.evalValue(previousValue);
    const T currentFunc = function.evalValue(currentValue);
    const T slope = (currentFunc - previousFunc) / difference;

    if (slope == T{0} || !std::isfinite(slope))
    {
        throw std::domain_error("ChordOperator expects a nonzero, finite slope");
    }

    const T nextValue = currentValue - (currentFunc / slope);

    if (!std::isfinite(nextValue))
    {
        throw std::domain_error("ChordOperator produced a non finite guess");
    }

    return{currentValue, nextValue};


}

template class ChordOperator<float>;
template class ChordOperator<double>;

/* --------------------------------------------------------------------------- */


