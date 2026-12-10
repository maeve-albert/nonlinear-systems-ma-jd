#include "aitken_operator.hh"
#include <cmath>
#include <stdexcept>

/* -------------------------------------------------------------------------- */
template <typename T>
AitkenOperator<T>::AitkenOperator(AbstractFixedPointOperator<T>& baseOp) :
    baseOp(baseOp)
{}

/* --------------------------------------------------------------------------- */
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
template <typename T>
void AitkenOperator<T>::reset() {
    baseOp.reset();
}

/* --------------------------------------------------------------------------- */
template class AitkenOperator<float>;
template class AitkenOperator<double>;




