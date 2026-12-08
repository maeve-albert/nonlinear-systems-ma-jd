#ifndef __AITKEN_OPERATOR__HH__
#define __AITKEN_OPERATOR__HH__

/* -------------------------------------------------------------------------- */
#include "abstract_fixed_point_operator.hh"

template <typename T>
class AitkenOperator: public AbstractFixedPointOperator<T> {

private:
    // Members
    AbstractFixedPointOperator<T>& baseOp; // Aitken acceleration can use any fixed point operator.

public:
    // Constructors/Destructors
    AitkenOperator(AbstractFixedPointOperator<T>& baseOp);

    // Methods
    T evaluate(const AbstractFunction<T>& f, T current) override;

};

/* -------------------------------------------------------------------------- */
#endif //__AITKEN_OPERATOR__HH__