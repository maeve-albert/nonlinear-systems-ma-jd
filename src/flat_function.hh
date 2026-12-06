#ifndef __FLAT_FUNCTION__HH__
#define __FLAT_FUNCTION__HH__

/* -------------------------------------------------------------------------- */
#include "abstract_function.hh"

/**
  * Documentation TODO
  */

template <typename T>
class FlatFunction: public AbstractFunction<T>{
  /* ------------------------------------------------------------------------ */
  /* Members                                                                  */
  /* ------------------------------------------------------------------------ */

private:
  //!Documentation TODO
  T intercept;

  /* ------------------------------------------------------------------------ */
  /* Constructors/Destructors                                                 */
  /* ------------------------------------------------------------------------ */

public:

  // The default function is y=1.
  explicit FlatFunction(T interceptValue = 1);

  /* ------------------------------------------------------------------------ */
  /* Methods                                                                  */
  /* ------------------------------------------------------------------------ */

public:

  //! Documentation TODO
  T evalJacobian(T x) const override;
  //! Documentation TODO
  T evalValue(T x) const override;

};

/* -------------------------------------------------------------------------- */
#endif //__FLAT_FUNCTION__HH__
