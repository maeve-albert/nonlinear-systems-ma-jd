#ifndef __PARSED_FUNCTION__HH__
#define __PARSED_FUNCTION__HH__

/* -------------------------------------------------------------------------- */
#include <string>
#include <symengine/expression.h>
#include "abstract_function.hh"

/**
  * Documentation TODO
  */


template <typename T>
class ParsedFunction: public AbstractFunction<T>{
  /* ------------------------------------------------------------------------ */
  /* Members                                                                  */
  /* ------------------------------------------------------------------------ */

private:

  //!Documentation TODO
  SymEngine::Expression inputParsed;
  //!Documentation TODO
  SymEngine::Expression jacobianParsed;


  /* ------------------------------------------------------------------------ */
  /* Constructors/Destructors                                                 */
  /* ------------------------------------------------------------------------ */

public:

  //! Documentation TODO
  ParsedFunction(std::string expression);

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
#endif //__PARSED_FUNCTION__HH__
