#ifndef __AITKEN_OPERATOR__HH__
#define __AITKEN_OPERATOR__HH__

/* -------------------------------------------------------------------------- */
#include "abstract_fixed_point_operator.hh"

/**
 * @file aitken_operator.hh
 * @brief Aitken delta-squared acceleration of another fixed-point operator.
 */

/**
 * @brief Accelerates any fixed-point operator with Aitken's delta-squared process.
 *
 * From x_k it computes x1 = g(x_k) and x2 = g(x1) with the wrapped operator g,
 * and returns
 * \f[ x_{k+1} = x_k - \frac{(x_1 - x_k)^2}{x_2 - 2x_1 + x_k}. \f]
 * If the denominator is zero, x2 is returned.
 *
 * @tparam T Floating-point type, float or double.
 */
template <typename T>
class AitkenOperator: public AbstractFixedPointOperator<T> {

private:
    AbstractFixedPointOperator<T>& baseOp; ///< Aitken acceleration can use any fixed point operator.

public:
    /**
     * @brief Wrap a fixed-point operator.
     * @param baseOp Operator g to accelerate (Picard, Newton or Chord).
     */
    AitkenOperator(AbstractFixedPointOperator<T>& baseOp);

    /**
     * @brief Compute one accelerated step from two steps of the wrapped operator.
     * @param f       Function f.
     * @param current Current iterate x_k.
     * @return The accelerated iterate x_{k+1}.
     */
    T evaluate(const AbstractFunction<T>& f, T current) override;

    /// @brief Reset the wrapped operator.
    void reset() override;
};

/* -------------------------------------------------------------------------- */
#endif //__AITKEN_OPERATOR__HH__