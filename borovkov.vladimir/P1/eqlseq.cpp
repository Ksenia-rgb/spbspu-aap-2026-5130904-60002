#include "eqlseq.hpp"

namespace borovkov
{
  EqlSeq::EqlSeq():
    current_count_(0),
    max_count_(0),
    previous_number_(0)
  {}

  void EqlSeq::next(int i)
  {
    if (current_count_ == 0)
    {
      current_count_++;
      previous_number_ = i;
    }
    else
    {
      if (previous_number_ == i)
      {
        current_count_++;
        previous_number_ = i;
      }
      else
      {
        current_count_ = 1;
        previous_number_ = i;
      }
    }
    if (max_count_ < current_count_)
    {
      max_count_ = current_count_;
    }
  }

  size_t EqlSeq::result() const
  {
    return max_count_;
  }
}
