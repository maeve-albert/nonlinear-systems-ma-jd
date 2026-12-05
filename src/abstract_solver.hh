#ifndef __ABSTRACT_SOLVER__HH__
#define __ABSTRACT_SOLVER__HH__

/* -------------------------------------------------------------------------- */

/**
  * Documentation TODO
  */


#include <vector>
#include "abstract_function.hh"


template <typename T>
struct Answer {
  int convergence;
  std::vector<T> roots;
};


template <typename T>
class AbstractSolver{
  /* ------------------------------------------------------------------------ */
  /* Members                                                                  */
  /* ------------------------------------------------------------------------ */

protected:
  //!Documentation TODO
  float epsilon;
  //!Documentation TODO
  AbstractFunction<T>& function;


  /* ------------------------------------------------------------------------ */
  /* Methods                                                                  */
  /* ------------------------------------------------------------------------ */

public:

  //! Documentation TODO
  virtual Answer<T> solveEquation()=0;


};

/* -------------------------------------------------------------------------- */
#endif //__ABSTRACT_SOLVER__HH__
