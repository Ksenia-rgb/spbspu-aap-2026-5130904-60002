#include "countsequance.hpp"

namespace borovkov
{
  CountSequence::CountSequence():
    count_(0)
  {}

  size_t CountSequence::result() const
  {
    return count_;
  }

  void CountSequence::next(int)
  {
    count_++;
  }
}
