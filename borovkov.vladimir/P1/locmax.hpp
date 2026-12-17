#ifndef LOCMAX_HPP
#define LOCMAX_HPP

#include "iseqproperty.hpp"
#include "countsequance.hpp"

namespace borovkov
{
  class LocMax: public ISeqProperty
  {
  public:
    LocMax();

    void next(int i) override;

    size_t result() const override;

  private:
    CountSequence counter_;
    size_t count_local_max_;
    int left_;
    int middle_;
    int right_;
  };
}

#endif
