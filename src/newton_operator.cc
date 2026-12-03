#include "newton_operator.hh"
#include <cmath>
#include <stdexcept>

/* -------------------------------------------------------------------------- */
template <typename T>
NewtonOperator<T>::NewtonOperator()
{
}



/* --------------------------------------------------------------------------- */
template <typename T>
std::vector<T> NewtonOperator<T>::evaluate(AbstractFunction<T>& function, std::vector<T> current)
{
    if (current.size() != 1)
    {
        throw std::invalid_argument("NewtonOperator expects 1 guess\n");
    }

    const T x = current[0];
    const T derivative = function.evalJacobian(x); // evaljacob gets derivative

    if (derivative == T{0} || !std::isfinite(derivative))
    {
        throw std::domain_error("Newton step requires a nonzero, finite derivative\n");
    }

    const T g = x - function.evalValue(x)/ derivative;

    if (!std::isfinite(g))
    {
        throw std::domain_error("Next step is not finite\n");
    }

    return{g};
}

template class NewtonOperator<float>;
template class NewtonOperator<double>;



/* --------------------------------------------------------------------------- */


