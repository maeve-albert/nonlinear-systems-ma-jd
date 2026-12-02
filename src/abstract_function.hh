#ifndef __ABSTRACT_FUNCTION__HH__
#define __ABSTRACT_FUNCTION__HH__

/* -------------------------------------------------------------------------- */

/**
  * Documentation TODO
  */

template <typename T>
class AbstractFunction{

  /* ------------------------------------------------------------------------ */
  /* Methods                                                                  */
  /* ------------------------------------------------------------------------ */

public:

  //! Documentation TODO
  virtual T evalJacobian(T x) const = 0;
  //! Documentation TODO
  virtual T evalValue(T x) const = 0;

};

/* -------------------------------------------------------------------------- */
#endif //__ABSTRACT_FUNCTION__HH__
