#ifndef __PARSED_FUNCTION__HH__
#define __PARSED_FUNCTION__HH__

/* -------------------------------------------------------------------------- */
#include <string>
#include <symengine/symbol.h>
#include <symengine/expression.h>
#include <symengine/lambda_double.h>
#include "abstract_function.hh"

/**
 * @file parsed_function.hh
 * @brief Function given as a text formula, parsed with SymEngine.
 */

/**
 * @brief Function built from a user-typed formula such as "x^2 - 2".
 *
 * SymEngine parses the formula, differentiates it symbolically to get the
 * derivative, and compiles both into fast numeric evaluators.
 *
 * @tparam T Floating-point type, float or double.
 */
template <typename T>
class ParsedFunction: public AbstractFunction<T>{

private:
  SymEngine::RCP<const SymEngine::Symbol> variable;   ///< the independent variable
  SymEngine::Expression function;                     ///< the parsed formula f
  SymEngine::Expression jacobian;                     ///< the derivative f'
  // Evaluators are a tool, not part of the object's observable state.
  // We make them mutable so they can change even inside const methods.
  mutable SymEngine::LambdaRealDoubleVisitor functionEval;  ///< numeric evaluator for f
  mutable SymEngine::LambdaRealDoubleVisitor jacobianEval;  ///< numeric evaluator for f'

public:

  /**
   * @brief Parse a formula and build its derivative.
   * @param functionString Formula
   * @param variableString Name of the variable used in the formula
   * @throws SymEngine::ParseError If the formula cannot be parsed.
   */
  ParsedFunction(const std::string& functionString, const std::string& variableString);

  /**
   * @brief Evaluate the parsed formula.
   * @param x Point at which to evaluate.
   * @return f(x).
   */
  T evalValue(T x) const override;

  /**
   * @brief Evaluate the derivative.
   * @param x Point at which to evaluate.
   * @return f'(x).
   */
  T evalJacobian(T x) const override;

};

/* -------------------------------------------------------------------------- */
#endif //__PARSED_FUNCTION__HH__
