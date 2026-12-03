#ifndef __PICARD_OPERATOR__HH__
#define __PICARD_OPERATOR__HH__

/* -------------------------------------------------------------------------- */
#include "abstract_fixed_point_operator.hh"


template <typename T>
class PicardOperator: public AbstractFixedPointOperator<T>{

private:
  T lambda; // store value for evaluate
public:
  PicardOperator(T lambda);
  // constructor


  std::vector<T> evaluate(AbstractFunction<T>& function, std::vector<T> current) override;

};

/* -------------------------------------------------------------------------- */
#endif //__PICARD_OPERATOR__HH__
