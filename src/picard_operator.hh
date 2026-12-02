#ifndef __PICARD_OPERATOR__HH__
#define __PICARD_OPERATOR__HH__

/* -------------------------------------------------------------------------- */
#include "abstract_fixed_point_operator.hh"

/**
  * Documentation TODO
  */

template <typename T>
class PicardOperator: public AbstractFixedPointOperator<T>{

  /* ------------------------------------------------------------------------ */
  /* Constructors/Destructors                                                 */
  /* ------------------------------------------------------------------------ */

public:

  //! Documentation TODO
  PicardOperator();

  /* ------------------------------------------------------------------------ */
  /* Methods                                                                  */
  /* ------------------------------------------------------------------------ */

public:

  //! Documentation TODO
  std::vector<T> evaluate(AbstractFunction<T>& f, std::vector<T> current);

};

/* -------------------------------------------------------------------------- */
#endif //__PICARD_OPERATOR__HH__
