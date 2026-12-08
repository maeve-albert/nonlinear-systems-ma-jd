#ifndef __PARSED_FUNCTION__HH__
#define __PARSED_FUNCTION__HH__

/* -------------------------------------------------------------------------- */
#include <string>
#include <symengine/symbol.h>
#include <symengine/expression.h>
#include <symengine/lambda_double.h>
#include "abstract_function.hh"

template <typename T>
class ParsedFunction: public AbstractFunction<T>{

private:
  // Members
  SymEngine::RCP<const SymEngine::Symbol> variable;
  SymEngine::Expression function;
  SymEngine::Expression jacobian;
  // Evaluators are a tool, not part of the object's observable state.
  // We make them mutable so they can change even inside const methods.
  mutable SymEngine::LambdaRealDoubleVisitor functionEval;
  mutable SymEngine::LambdaRealDoubleVisitor jacobianEval;

public:

  // Constructors/Destructors
  ParsedFunction(const std::string& functionString, const std::string& variableString);

  // Methods
  T evalValue(T x) const override;
  T evalJacobian(T x) const override;

  SymEngine::Expression getVariable() const;
  SymEngine::Expression getFunction() const;
  SymEngine::Expression getJacobian() const;

};

/* -------------------------------------------------------------------------- */
#endif //__PARSED_FUNCTION__HH__
