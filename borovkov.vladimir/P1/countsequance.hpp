#ifndef COUNTSEQUANCE_HPP
#define COUNTSEQUANCE_HPP

#include "iseqproperty.hpp"

namespace borovkov
{
  class CountSequence: public ISeqProperty
  {
  public:
    CountSequence();

    size_t result() const override;

    void next(int) override;

  private:
    size_t count_;
  };
}

#endif
