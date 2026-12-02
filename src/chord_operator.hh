#ifndef __CHORD_OPERATOR__HH__
#define __CHORD_OPERATOR__HH__

/* -------------------------------------------------------------------------- */
#include "abstract_fixed_point_operator.hh"

/**
  * Documentation TODO
  */

template <typename T>
class ChordOperator: public AbstractFixedPointOperator<T>{

  /* ------------------------------------------------------------------------ */
  /* Constructors/Destructors                                                 */
  /* ------------------------------------------------------------------------ */

public:

  //! Documentation TODO
  ChordOperator(AbstractFunction<T>& function, std::vector<T> initialValue);

  /* ------------------------------------------------------------------------ */
  /* Methods                                                                  */
  /* ------------------------------------------------------------------------ */

public:

  //! Documentation TODO
  std::vector<T> evaluate(AbstractFunction<T>& function, std::vector<T> current) override;

};

/* -------------------------------------------------------------------------- */
#endif //__CHORD_OPERATOR__HH__
