#ifndef __ABSTRACT_FUNCTION__HH__
#define __ABSTRACT_FUNCTION__HH__

/* -------------------------------------------------------------------------- */

#include <type_traits>

/**
  * Documentation TODO
  */

template <typename T>
class AbstractFunction{
  // Verify that the templated type is valid.
  static_assert(std::is_same<T, float>::value || std::is_same<T, double>::value, "Templated type must be float or double.");

  /* ------------------------------------------------------------------------ */
  /* Constructors/Destructors                                                 */
  /* ------------------------------------------------------------------------ */

public:
  virtual ~AbstractFunction() = default;

  /* ------------------------------------------------------------------------ */
  /* Methods                                                                  */
  /* ------------------------------------------------------------------------ */

public:

  //! Documentation TODO
  virtual T evalValue(T x) const = 0;
  //! Documentation TODO
  virtual T evalJacobian(T x) const = 0;

};

/* -------------------------------------------------------------------------- */
#endif //__ABSTRACT_FUNCTION__HH__
