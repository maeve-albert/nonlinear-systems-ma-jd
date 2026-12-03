#ifndef __NEWTON_OPERATOR__HH__
#define __NEWTON_OPERATOR__HH__

/* -------------------------------------------------------------------------- */
#include "abstract_fixed_point_operator.hh"
#include <vector>


template <typename T>
class NewtonOperator: public AbstractFixedPointOperator<T>
{
public:
  NewtonOperator();

  std::vector<T> evaluate(AbstractFunction<T>& f, std::vector<T> current) override;

};

/* -------------------------------------------------------------------------- */
#endif //__NEWTON_OPERATOR__HH__
