#ifndef __RUN_SORTER__HH__
#define __RUN_SORTER__HH__

/* -------------------------------------------------------------------------- */
# include <string>
#include "abstract_function.hh"
#include "abstract_solver.hh"

/**
  * Documentation TODO
  */

template <typename T>
class RunSorter{

  /* ------------------------------------------------------------------------ */
  /* Members                                                                  */
  /* ------------------------------------------------------------------------ */

private:

  //!Documentation TODO
  AbstractFunction<T>& function;
  //!Documentation TODO
  AbstractSolver<T>& method;

  /* ------------------------------------------------------------------------ */
  /* Constructors/Destructors                                                 */
  /* ------------------------------------------------------------------------ */

public:

  //! Documentation TODO
  RunSorter(std::string function, std::string method);
  //! Documentation TODO
  RunSorter(AbstractFunction<T>& function, AbstractSolver<T>& method);

};

/* -------------------------------------------------------------------------- */
#endif //__RUN_SORTER__HH__
