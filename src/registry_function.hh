#ifndef __REGISTRY_FUNCTION__HH__
#define __REGISTRY_FUNCTION__HH__

/* -------------------------------------------------------------------------- */

#include <string>
#include <unordered_map>
#include <memory> // for std::shared_ptr
#include "abstract_function.hh"

template <typename T>
class RegistryFunction
{
private:
  std::unordered_map<std::string, std::shared_ptr<AbstractFunction<T>>> functionMap;

public:
  std::string convertedFunction;
  std::string variable;
  std::string convertToLowerCase(std::string function);

  RegistryFunction(std::string function, std::string variable);

  std::shared_ptr<AbstractFunction<T>> getFunction();
};

/* -------------------------------------------------------------------------- */
#endif //__REGISTRY_FUNCTION__HH__
