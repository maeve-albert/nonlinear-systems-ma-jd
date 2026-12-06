#ifndef __PARSED_FUNCTION__HH__
#define __PARSED_FUNCTION__HH__

/* -------------------------------------------------------------------------- */
#include <string>
#include <symengine/symbol.h>
#include <symengine/expression.h>
#include <symengine/lambda_double.h>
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
  SymEngine::RCP<const SymEngine::Symbol> variable;
  //!Documentation TODO
  SymEngine::Expression function;
  //!Documentation TODO
  SymEngine::Expression jacobian;
  // Evaluators are a tool, not part of the object's observable state.
  // We make them mutable so they can change even inside const methods.
  mutable SymEngine::LambdaRealDoubleVisitor functionEval;
  mutable SymEngine::LambdaRealDoubleVisitor jacobianEval;


  /* ------------------------------------------------------------------------ */
  /* Constructors/Destructors                                                 */
  /* ------------------------------------------------------------------------ */

public:

  //! Documentation TODO
  ParsedFunction(const std::string& functionString, const std::string& variableString);

  /* ------------------------------------------------------------------------ */
  /* Methods                                                                  */
  /* ------------------------------------------------------------------------ */

public:

  //! Documentation TODO
  T evalValue(T x) const override;
  //! Documentation TODO
  T evalJacobian(T x) const override;

  //! Documentation TODO
  SymEngine::Expression getVariable() const;
  //! Documentation TODO
  SymEngine::Expression getFunction() const;
  //! Documentation TODO
  SymEngine::Expression getJacobian() const;

};

/* -------------------------------------------------------------------------- */
#endif //__PARSED_FUNCTION__HH__
