#ifndef __ROOT_INTERVAL_OPERATOR__HH__
#define __ROOT_INTERVAL_OPERATOR__HH__

/* -------------------------------------------------------------------------- */

#include <tuple>
#include "abstract_function.hh"

/**
  * Documentation TODO
  */

template <typename T>
class RootIntervalOperator{

  /* ------------------------------------------------------------------------ */
  /* Members                                                                  */
  /* ------------------------------------------------------------------------ */

private:

  //!Documentation TODO
  T lowerValue;
  //!Documentation TODO
  T upperValue;

  /* ------------------------------------------------------------------------ */
  /* Constructors/Destructors                                                 */
  /* ------------------------------------------------------------------------ */

public:

  //! Documentation TODO
  RootIntervalOperator(T lowerValue, T upperValue);

  /* ------------------------------------------------------------------------ */
  /* Methods                                                                  */
  /* ------------------------------------------------------------------------ */

public:

  //! Documentation TODO
  std::tuple<bool, T, T> evaluate(AbstractFunction<T>& function, float epsilon);

};

/* -------------------------------------------------------------------------- */
#endif //__ROOT_INTERVAL_OPERATOR__HH__
