#include <stdexcept>
#include "abstract_solver.hh"

/* -------------------------------------------------------------------------- */
template <typename T>
AbstractSolver<T>::AbstractSolver(const AbstractFunction<T>& function, float epsilon) :
    function(function),
    epsilon(epsilon)
{ if (epsilon <= 0) {
    throw std::invalid_argument("'epsilon' must be positive.");
}}

/* -------------------------------------------------------------------------- */
template class AbstractSolver<float>;
template class AbstractSolver<double>;