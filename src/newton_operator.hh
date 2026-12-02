#ifndef __NEWTON_OPERATOR__HH__
#define __NEWTON_OPERATOR__HH__

/* -------------------------------------------------------------------------- */
#include "abstract_fixed_point_operator.hh"

/**
  * Documentation TODO
  */

template <typename T>
class NewtonOperator: public AbstractFixedPointOperator<T>{

  /* ------------------------------------------------------------------------ */
  /* Constructors/Destructors                                                 */
  /* ------------------------------------------------------------------------ */

public:

  //! Documentation TODO
  NewtonOperator();

  /* ------------------------------------------------------------------------ */
  /* Methods                                                                  */
  /* ------------------------------------------------------------------------ */

public:

  //! Documentation TODO
  std::vector<T> evaluate(AbstractFunction<T>& f, std::vector<T> current);

};

/* -------------------------------------------------------------------------- */
#endif //__NEWTON_OPERATOR__HH__
