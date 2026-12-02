#ifndef __REGISTRY_SOLVER__HH__
#define __REGISTRY_SOLVER__HH__

/* -------------------------------------------------------------------------- */

#include <string>
#include <unordered_map>
#include "abstract_solver.hh"

/**
  * Documentation TODO
  */

template <typename T>
class RegistrySolver{

  /* ------------------------------------------------------------------------ */
  /* Members                                                                  */
  /* ------------------------------------------------------------------------ */

private:

  //!Documentation TODO
  std::unordered_map<std::string, AbstractSolver<T>> map;

};

/* -------------------------------------------------------------------------- */
#endif //__REGISTRY_SOLVER__HH__
