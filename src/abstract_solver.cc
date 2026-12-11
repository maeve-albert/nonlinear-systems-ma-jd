#include <stdexcept>
#include "abstract_solver.hh"

/* -------------------------------------------------------------------------- */
// constructor
template <typename T>
AbstractSolver<T>::AbstractSolver(const AbstractFunction<T>& function, float epsilon) :
    function(function),
    epsilon(epsilon)
{ if (epsilon <= 0) {
    // don't let the user construct a solver with invalid input argument
    throw std::invalid_argument("'epsilon' must be positive.");
    }
}

/* -------------------------------------------------------------------------- */
template class AbstractSolver<float>;
template class AbstractSolver<double>;