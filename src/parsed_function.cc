#include "parsed_function.hh"

/* -------------------------------------------------------------------------- */
template <typename T>
ParsedFunction<T>::ParsedFunction(const std::string& functionString, const std::string& variableString) :
    variable(SymEngine::symbol(variableString)),
    function(functionString),
    jacobian(function.diff(variable))
{   // We can't call a method on a member in the list.
    // The list creates the two members, and the body configures them.
    functionEval.init({variable}, *function.get_basic());
    jacobianEval.init({variable}, *jacobian.get_basic());
}


/* --------------------------------------------------------------------------- */
template <typename T>
T ParsedFunction<T>::evalValue(T x) const{
    return static_cast<T>(functionEval.call({static_cast<double>(x)}));
}



/* --------------------------------------------------------------------------- */
template <typename T>
T ParsedFunction<T>::evalJacobian(T x) const{
    return static_cast<T>(jacobianEval.call({static_cast<double>(x)}));
}


/* --------------------------------------------------------------------------- */
template <typename T>
SymEngine::Expression ParsedFunction<T>::getVariable() const {
    return SymEngine::Expression(variable);
}


/* --------------------------------------------------------------------------- */
template <typename T>
SymEngine::Expression ParsedFunction<T>::getFunction() const {
    return function;
}


/* --------------------------------------------------------------------------- */
template <typename T>
SymEngine::Expression ParsedFunction<T>::getJacobian() const {
    return jacobian;
}


/* --------------------------------------------------------------------------- */
template class ParsedFunction<float>;
template class ParsedFunction<double>;



