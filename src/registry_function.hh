#ifndef __REGISTRY_FUNCTION__HH__
#define __REGISTRY_FUNCTION__HH__

/* -------------------------------------------------------------------------- */
#include <string>
#include <unordered_map>
#include <memory>
#include "abstract_function.hh"

template <typename T>
class RegistryFunction{

private:
  // Members
  std::unordered_map<std::string, std::shared_ptr<AbstractFunction<T>>> map;

};

/* -------------------------------------------------------------------------- */
#endif //__REGISTRY_FUNCTION__HH__
