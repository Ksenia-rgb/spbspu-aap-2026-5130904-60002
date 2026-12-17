#ifndef ISEQPROPERTY_HPP
#define ISEQPROPERTY_HPP

#include <cstddef>

namespace borovkov
{
  struct ISeqProperty
  {
    size_t operator()() const;

    void operator()(int i);

    virtual ~ISeqProperty() = default;

  private:
    virtual size_t result() const = 0;
    virtual void next(int i) = 0;
  };
}

#endif
