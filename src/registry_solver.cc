#include "registry_solver.hh"
/* -------------------------------------------------------------------------- */

#include <cctype>
#include <string>
#include <stdexcept>

/* -------------------------------------------------------------------------- */

// convert every char in string to a lower case to match name
template <typename T>
std::string RegistrySolver<T>::convertToLowerCase(std::string solver)
{
    std::string toConvert = solver;
    std::string lowerCase;

    for (int i = 0; i < toConvert.length(); i++)
    {
        if (isspace(toConvert[i]) == true)
        {
            continue;
        }
        lowerCase += tolower(toConvert[i]);
    }
    return lowerCase;
}

template <typename T>
RegistrySolver<T>::RegistrySolver(std::string solver)
    :convertedSolver(convertToLowerCase(solver))
{
    methodMap["bisection"] = Method::Bisection;
    methodMap["fixedpoint"] = Method::FixedPoint;
    methodMap["picard"] = Method::FixedPoint;
    methodMap["chord"] = Method::FixedPoint;
    methodMap["newton"] = Method::FixedPoint;

    updateMap["picard"] = Update::Picard;
    updateMap["chord"] = Update::Chord;
    updateMap["newton"] = Update::Newton;

}

template <typename T>
Method RegistrySolver<T>::getMethod()
{
    std::unordered_map<std::string, Method>::iterator match = methodMap.find(convertedSolver);

    if (match != methodMap.end())
    {
        return match->second;
    }

    throw std::invalid_argument("Invalid solver method");
}

template <typename T>
std::optional<Update> RegistrySolver<T>::getUpdate()
{
    std::unordered_map<std::string, Update>::iterator match = updateMap.find(convertedSolver);

    // check if .find() could return key or returned updateMap.end
    if (match != updateMap.end())
    {
        return match->second;
    }
    if (convertedSolver == "bisection" || convertedSolver == "fixedpoint")
    {
        return std::nullopt;
    }

    throw std::invalid_argument("Invalid solver method");
}

/* --------------------------------------------------------------------------- */
template class RegistrySolver<float>;
template class RegistrySolver<double>;