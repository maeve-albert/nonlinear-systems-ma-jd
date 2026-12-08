#ifndef __REGISTRY_SOLVER__HH__
#define __REGISTRY_SOLVER__HH__

/* -------------------------------------------------------------------------- */
#include <string>
#include <unordered_map>
#include "abstract_solver.hh"

template <typename T>
class RegistrySolver{

private:
  // Members
  std::unordered_map<std::string, AbstractSolver<T>&> map;

};

/* -------------------------------------------------------------------------- */
#endif //__REGISTRY_SOLVER__HH__
