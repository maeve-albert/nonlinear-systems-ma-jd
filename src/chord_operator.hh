#ifndef __CHORD_OPERATOR__HH__
#define __CHORD_OPERATOR__HH__

/* -------------------------------------------------------------------------- */
#include "abstract_fixed_point_operator.hh"

template <typename T>
class ChordOperator: public AbstractFixedPointOperator<T>{
private:
  std::vector<T> initialValue;

public:
  ChordOperator(AbstractFunction<T>& function, std::vector<T> initialValue);
  std::vector<T> evaluate(AbstractFunction<T>& function, std::vector<T> current) override;

};

/* -------------------------------------------------------------------------- */
#endif //__CHORD_OPERATOR__HH__
