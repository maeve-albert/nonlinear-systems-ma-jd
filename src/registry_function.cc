#include "registry_function.hh"
#include <cctype>
#include <string>

#include "flat_function.hh"
#include "power_function.hh"
#include "sin_function.hh"
#include "parsed_function.hh"
/* -------------------------------------------------------------------------- */

// convert every char in string to a lower case to match name
template <typename T>
std::string RegistryFunction<T>::convertToLowerCase(std::string function)
{
    std::string toConvert = function;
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
RegistryFunction<T>::RegistryFunction(std::string function, std::string variable)
    : convertedFunction(convertToLowerCase(function)), variable (variable)
{
    functionMap["sin"] = std::make_shared<SinFunction<T>>();
    functionMap["square"] = std::make_shared<PowerFunction<T>>(1, 2, 0);
    functionMap["cube"] = std::make_shared<PowerFunction<T>>(1, 3, 0);
    functionMap["flat"] = std::make_shared<FlatFunction<T>>();


}

template <typename T>
std::shared_ptr<AbstractFunction<T>> RegistryFunction<T>::getFunction()
{
    typename std::unordered_map<std::string,
    std::shared_ptr<AbstractFunction<T>>>::iterator match=
        functionMap.find(convertedFunction);

    if (match != functionMap.end())
    {
        return match->second;
    }
    return std::make_shared<ParsedFunction<T>>(convertedFunction, variable);
}

template class RegistryFunction<float>;
template class RegistryFunction<double>;