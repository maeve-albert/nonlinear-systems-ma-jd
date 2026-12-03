#include "picard_operator.hh"

#include <stdexcept>
/* -------------------------------------------------------------------------- */
template <typename T>
PicardOperator<T>::PicardOperator(T lambda)
    : lambda(lambda) // pass lambda val into lambda member
{
}



/* --------------------------------------------------------------------------- */
template <typename T>
std::vector<T> PicardOperator<T>::evaluate(AbstractFunction<T>& function, std::vector<T> current)
{
    if (current.size() != 1)
    {
        throw std::invalid_argument("PicardOperator expects 1 guess\n");
    }

    const T x = current[0]; // read 1st element of vector
    const T g = x - lambda*function.evalValue(x); // g = x - scaledf
    // next guess

    return {g}; // evalVal will return 1 number of type T,
    // calc new num to put in 1 element vec
    // overrid3e abstractfixpop<T>::evaluate() which returns std::vector<T>
    // override needs to match return type so return {g}
}

template class PicardOperator<float>;
template class PicardOperator<double>;
// two template versions
// avoid linker fail = explicit instantiation:
// lets solver find right compiled func when files linked
// tell compiler build once w T = float and once w T = double
// tell compiler to gen specific version of a class template


/* --------------------------------------------------------------------------- */


