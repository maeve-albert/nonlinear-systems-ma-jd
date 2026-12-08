#include "abstract_solver.hh"

/* -------------------------------------------------------------------------- */
template <typename T>
AbstractSolver<T>::AbstractSolver(const AbstractFunction<T>& function, float epsilon) :
    function(function),
    epsilon(epsilon)
{}

/* -------------------------------------------------------------------------- */
template class AbstractSolver<float>;
template class AbstractSolver<double>;