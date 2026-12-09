#ifndef __REGISTRY_SOLVER__HH__
#define __REGISTRY_SOLVER__HH__

/* -------------------------------------------------------------------------- */

#include <string>
#include <unordered_map>
#include "root_finder.hh"
#include <optional>

template <typename T>
class RegistrySolver
{
private:
  std::unordered_map<std::string, Method> methodMap;
  std::unordered_map<std::string, Update> updateMap;

public:
  std::string convertedSolver;
  std::string convertToLowerCase(std::string solver);

  RegistrySolver(std::string solver);

  Method getMethod();
  std::optional<Update> getUpdate();
};

/* -------------------------------------------------------------------------- */
#endif //__REGISTRY_SOLVER__HH__
