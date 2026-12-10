#ifndef __REGISTRY_FUNCTION__HH__
#define __REGISTRY_FUNCTION__HH__

/* -------------------------------------------------------------------------- */

#include <string>
#include <unordered_map>
#include <memory> // for std::shared_ptr
#include "abstract_function.hh"

/**
 * @file registry_function.hh
 * @brief Turns the user's text input into a function object.
 */

/**
 * @brief Maps a function name or formula typed by the user to a function.
 *
 * The names "sin", "square", "cube" and "flat" give the built-in functions
 * (case is ignored). Any other text is treated as a formula and parsed with
 * ParsedFunction.
 *
 * @tparam T Floating-point type, float or double.
 */
template <typename T>
class RegistryFunction
{
private:
  /// Built-in functions, keyed by lower-case name.
  std::unordered_map<std::string, std::shared_ptr<AbstractFunction<T>>> functionMap;

public:
  std::string convertedFunction;    ///< user input, lower case without spaces
  std::string variable;             ///< variable name used in a formula

  /**
   * @brief Lower-case a string and remove its spaces.
   * @param function Text to convert.
   * @return The converted text.
   */
  std::string convertToLowerCase(std::string function);

  /**
   * @brief Register the built-in functions and store the user's input.
   * @param function Function name or formula.
   * @param variable Variable name used in the formula.
   */
  RegistryFunction(std::string function, std::string variable);

  /**
   * @brief Get the function the user asked for.
   * @return The built-in function with that name, or a ParsedFunction of the formula.
   */
  std::shared_ptr<AbstractFunction<T>> getFunction();
};

/* -------------------------------------------------------------------------- */
#endif //__REGISTRY_FUNCTION__HH__
