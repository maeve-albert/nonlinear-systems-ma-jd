#include "aitken_operator.hh"
#include <cmath>
#include <stdexcept>

/* -------------------------------------------------------------------------- */
// constructor
template <typename T>
AitkenOperator<T>::AitkenOperator(AbstractFixedPointOperator<T>& baseOp) :
    baseOp(baseOp)
{}

/* --------------------------------------------------------------------------- */
// override the evaluate method
template <typename T>
T AitkenOperator<T>::evaluate(const AbstractFunction<T>& function, T current) {
    // acceleration step
    T first = baseOp.evaluate(function, current);
    T second = baseOp.evaluate(function, first);

    T denom = second - 2 * first + current;

    // already converged
    if (denom == T{0}) {
        return second;
    }

    return current - (first - current) * (first - current) / denom;
}

/* --------------------------------------------------------------------------- */
// needed when used with chord operator
template <typename T>
void AitkenOperator<T>::reset() {
    baseOp.reset();
}

/* --------------------------------------------------------------------------- */
template class AitkenOperator<float>;
template class AitkenOperator<double>;




