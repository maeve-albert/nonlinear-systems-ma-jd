#include "flat_function.hh"
/* -------------------------------------------------------------------------- */
template <typename T>
FlatFunction<T>::FlatFunction(T interceptValue) :
    intercept(interceptValue)
{}


/* --------------------------------------------------------------------------- */
template <typename T>
T FlatFunction<T>::evalValue(T x) const{
    return intercept;
}


/* -------------------------------------------------------------------------- */
template <typename T>
T FlatFunction<T>::evalJacobian(T x) const{
    return 0;
}


/* --------------------------------------------------------------------------- */
template class FlatFunction<float>;
template class FlatFunction<double>;

