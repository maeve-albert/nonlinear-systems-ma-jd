#ifndef __ABSTRACT_FUNCTION__HH__
#define __ABSTRACT_FUNCTION__HH__

/* -------------------------------------------------------------------------- */

#include <type_traits>

template <typename T>
class AbstractFunction{

  // Verify that the templated type is valid.
  static_assert(std::is_same<T, float>::value || std::is_same<T, double>::value, "Templated type must be float or double.");

public:
  // Constructors/Destructors
  virtual ~AbstractFunction() = default;

  // Methods
  virtual T evalValue(T x) const = 0;
  virtual T evalJacobian(T x) const = 0;

};

/* -------------------------------------------------------------------------- */
#endif //__ABSTRACT_FUNCTION__HH__
