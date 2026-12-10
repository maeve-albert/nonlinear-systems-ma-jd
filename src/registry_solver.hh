#ifndef __REGISTRY_SOLVER__HH__
#define __REGISTRY_SOLVER__HH__

/* -------------------------------------------------------------------------- */

#include <string>
#include <unordered_map>
#include <optional>
#include "root_finder.hh"

/**
 * @file registry_solver.hh
 * @brief Turns the method name typed by the user into solver options.
 */

/**
 * @brief Maps a method name to a Method and, for fixed-point methods, an Update.
 *
 * Accepted names (case is ignored): "bisection", "fixedpoint", "picard",
 * "newton" and "chord".
 *
 * @tparam T Floating-point type, float or double.
 */

template <typename T>
class RegistrySolver
{
private:
  std::unordered_map<std::string, Method> methodMap;   ///< name -> method
  std::unordered_map<std::string, Update> updateMap;   ///< name -> fixed-point update

public:
  std::string convertedSolver;    ///< user input, lower case without spaces

  /**
   * @brief Lower-case a string and remove its spaces.
   * @param solver Text to convert.
   * @return The converted text.
   */
  std::string convertToLowerCase(std::string solver);

  /**
   * @brief Register the known names and store the user's input.
   * @param solver Method name typed by the user.
   */
  RegistrySolver(std::string solver);

  /**
   * @brief Method for the given name.
   * @return Method::Bisection or Method::FixedPoint.
   * @throws std::invalid_argument If the name is unknown.
   */
  Method getMethod();

  /**
   * @brief Fixed-point update for the given name.
   * @return The update, or std::nullopt for "bisection" and "fixedpoint".
   * @throws std::invalid_argument If the name is unknown.
   */
  std::optional<Update> getUpdate();
};

/* -------------------------------------------------------------------------- */
#endif //__REGISTRY_SOLVER__HH__
