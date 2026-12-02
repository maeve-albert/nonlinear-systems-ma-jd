#ifndef __ABSTRACT_FIXED_POINT_OPERATOR__HH__
#define __ABSTRACT_FIXED_POINT_OPERATOR__HH__

/* -------------------------------------------------------------------------- */

#include <vector>
#include "abstract_function.hh"

/**
  * Documentation TODO
  */

template <typename T>
class AbstractFixedPointOperator{

  /* ------------------------------------------------------------------------ */
  /* Methods                                                                  */
  /* ------------------------------------------------------------------------ */

public:

  //! Documentation TODO
  virtual std::vector<T> evaluate(AbstractFunction<T>& function, std::vector<T> current) = 0;

};

/* -------------------------------------------------------------------------- */
#endif //__ABSTRACT_FIXED_POINT_OPERATOR__HH__
