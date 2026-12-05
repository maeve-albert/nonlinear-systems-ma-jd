#ifndef __REGISTRY_FUNCTION__HH__
#define __REGISTRY_FUNCTION__HH__

/* -------------------------------------------------------------------------- */

#include <string>
#include <unordered_map>
#include "abstract_function.hh"

/**
  * Documentation TODO
  */

template <typename T>
class RegistryFunction{

  /* ------------------------------------------------------------------------ */
  /* Members                                                                  */
  /* ------------------------------------------------------------------------ */

private:

  //!Documentation TODO
  std::unordered_map<std::string, std::shared_ptr<AbstractFunction<T>>> map;

};

/* -------------------------------------------------------------------------- */
#endif //__REGISTRY_FUNCTION__HH__
