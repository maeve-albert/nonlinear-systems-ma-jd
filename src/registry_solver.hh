#ifndef __REGISTRY_SOLVER__HH__
#define __REGISTRY_SOLVER__HH__

/* -------------------------------------------------------------------------- */
#include <string>
#include <unordered_map>
#include "root_finder.hh"

template <typename T>
class RegistrySolver{

private:
  // Members
  std::unordered_map<std::string, SolverOptions<T>> map;

};

/* -------------------------------------------------------------------------- */
#endif //__REGISTRY_SOLVER__HH__
