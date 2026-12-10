#ifndef __SIN_FUNCTION__HH__
#define __SIN_FUNCTION__HH__

/* -------------------------------------------------------------------------- */
#include "abstract_function.hh"

/**
 * @file sin_function.hh
 * @brief Sine function f(x) = a * sin(w (x - s)) + c.
 */

/**
 * @brief Sine function f(x) = coefficient * sin(frequency * (x - shift)) + intercept.
 *
 * @tparam T Floating-point type, float or double.
 */
template <typename T>
class SinFunction: public AbstractFunction<T>{

private:
  T coefficient;    ///< amplitude a
  T frequency;      ///< angular frequency w
  T shift;          ///< horizontal shift s
  T intercept;      ///< vertical offset c

public:
  /**
   * @brief Create f(x) = a * sin(w (x - s)) + c. The default function is y=sin(x).
   * @param coefficientValue Amplitude a.
   * @param frequencyValue   Angular frequency w.
   * @param shiftValue       Horizontal shift s.
   * @param interceptValue   Vertical offset c.
   */
  explicit SinFunction(T coefficientValue = 1, T frequencyValue = 1, T shiftValue = 0, T interceptValue = 0);

  /**
   * @brief Evaluate the function.
   * @param x Point at which to evaluate.
   * @return a * sin(w (x - s)) + c.
   */
  T evalValue(T x) const override;

  /**
   * @brief Evaluate the derivative.
   * @param x Point at which to evaluate.
   * @return a * w * cos(w (x - s)).
   */
  T evalJacobian(T x) const override;

};

/* -------------------------------------------------------------------------- */
#endif //__SIN_FUNCTION__HH__
