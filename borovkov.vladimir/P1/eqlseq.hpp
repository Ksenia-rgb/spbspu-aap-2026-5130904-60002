#ifndef EQLSEQ_HPP
#define EQLSEQ_HPP

#include "iseqproperty.hpp"

namespace borovkov
{
  class EqlSeq: public ISeqProperty
  {
  public:
    EqlSeq();

    void next(int i) override;

    size_t result() const override;

  private:
    size_t current_count_;
    size_t max_count_;
    int previous_number_;
  };
}

#endif
