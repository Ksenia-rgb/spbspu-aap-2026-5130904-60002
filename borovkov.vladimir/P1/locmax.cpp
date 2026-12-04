#include "locmax.hpp"

#include <iostream>

namespace borovkov
{
  LocMax::LocMax():
    counter_(),
    count_local_max_(0),
    left_(0),
    middle_(0),
    right_(0)
  {}

  void LocMax::next(int i)
  {
    const size_t first_position = 1;
    const size_t second_position = 2;
    const size_t third_position = 3;

    counter_(i);
    if (counter_() == first_position)
    {
      left_ = i;
    }
    if (counter_() == second_position)
    {
      middle_ = i;
    }
    if (counter_() == third_position)
    {
      right_ = i;
    }
    if (counter_() > third_position)
    {
      left_ = middle_;
      middle_ = right_;
      right_ = i;
    }
    if ((counter_() >= third_position) && (middle_ > right_) && (middle_ > left_))
    {
      count_local_max_++;
    }
  }

  size_t LocMax::result() const
  {
    if (counter_() == 0)
    {
      throw std::out_of_range("Sequence is too short");
    }
    return count_local_max_;
  }
}
