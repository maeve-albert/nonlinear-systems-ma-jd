#include <cmath>
#include <stdexcept>
#include "newton_operator.hh"

/* -------------------------------------------------------------------------- */
// constructor
template <typename T>
NewtonOperator<T>::NewtonOperator() {}

/* --------------------------------------------------------------------------- */
// override evaluate
template <typename T>
T NewtonOperator<T>::evaluate(const AbstractFunction<T>& function, T current)
{
    const T value = function.evalValue(current);
    if (value == T{0}) return current;   // already on a root

    const T derivative = function.evalJacobian(current); // evalJacobian will return a number of type T
    if (derivative == T{0} || !std::isfinite(derivative))
    {
        throw std::domain_error("Newton step requires a nonzero, finite derivative.\n");
    }

    // g(x) = x - f(x)/f'(x)
    const T g = current - function.evalValue(current)/ derivative; // evalValue will return a number of type T
    if (!std::isfinite(g))
    {
        throw std::domain_error("Next step is not finite.\n");
    }

    return g;
}

/* --------------------------------------------------------------------------- */
template class NewtonOperator<float>;
template class NewtonOperator<double>;






