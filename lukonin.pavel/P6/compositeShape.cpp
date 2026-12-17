#include <iostream>
#include "compositeShape.hpp"

namespace lukonin
{
  const int CAPACITY_FACTOR = 2;

  CompositeShape::CompositeShape(const CompositeShape& other)
  {
    if (other.size_ > 0)
    {
      size_ = other.size_;
      capacity_ = other.capacity_;

      shps_ = new Shape*[capacity_]();

      try
      {
        for (size_t i = 0; i < size_; i++)
        {
          shps_[i] = other.shps_[i]->clone();
        }
      }
      catch (...)
      {
        for (size_t i = 0; i < size_; i++)
        {
          delete shps_[i];
        }
        delete[] shps_;
        shps_ = nullptr;
        throw;
      }
    }
  }

  CompositeShape::CompositeShape(CompositeShape&& other) noexcept
  {
    size_ = other.size_;
    capacity_ = other.capacity_;
    shps_ = other.shps_;

    other.size_ = 0;
    other.capacity_ = 0;
    other.shps_ = nullptr;
  }

  CompositeShape::~CompositeShape()
  {
    clear();
    delete[] shps_;
  }

  CompositeShape& CompositeShape::operator=(const CompositeShape& other)
  {
    if (this == &other)
    {
      return *this;
    }

    Shape** new_shps = nullptr;

    if (other.shps_ != nullptr)
    {
      new_shps = new Shape*[other.capacity_]();

      try
      {
        for (size_t i = 0; i < other.size_; i++)
        {
          new_shps[i] = other.shps_[i]->clone();
        }
      }
      catch (...)
      {
        for (size_t i = 0; i < other.size_; i++)
        {
          delete new_shps[i];
        }
        delete[] new_shps;

        throw;
      }
    }

    for (size_t i = 0; i < size_; i++)
    {
      delete shps_[i];
    }
    delete[] shps_;

    shps_ = new_shps;
    size_ = other.size_;
    capacity_ = other.capacity_;

    return *this;
  }

  CompositeShape& CompositeShape::operator=(CompositeShape&& other) noexcept
  {
    if (this == &other)
    {
      return *this;
    }

    for (size_t i = 0; i < size_; i++)
    {
      delete shps_[i];
    }
    delete[] shps_;

    size_ = other.size_;
    capacity_ = other.capacity_;
    shps_ = other.shps_;

    other.size_ = 0;
    other.capacity_ = 0;
    other.shps_ = nullptr;

    return *this;
  }

  void CompositeShape::preappend(Shape* shape)
  {
    add(shape, 0);
  }

  void CompositeShape::append(Shape* shape)
  {
    add(shape, size_);
  }

  void CompositeShape::add(Shape* shape, size_t index)
  {
    if (index > size_)
    {
      delete shape;
      throw std::out_of_range("OUT_OF_RANGE\n");
    }
    if (shape == nullptr)
    {
      throw std::invalid_argument("COMPOSITESHAPE_IS_NULLPTR\n");
    }

    if (size_ == capacity_)
    {
      const size_t new_cap = (capacity_ == 0) ? 2 : capacity_ * CAPACITY_FACTOR;

      try
      {
        reserve(new_cap);
      }
      catch (...)
      {
        delete shape;
        throw;
      }
    }

    for (size_t i = size_; i > index; i--)
    {
      shps_[i] = shps_[i - 1];
    }
    shps_[index] = shape;
    size_++;
  }

  Shape& CompositeShape::last()
  {
    return at(size_ - 1);
  }

  const Shape& CompositeShape::last() const
  {
    return at(size_ - 1);
  }

  Shape& CompositeShape::first()
  {
    return at(0);
  }

  const Shape& CompositeShape::first() const
  {
    return at(0);
  }

  Shape& CompositeShape::at(size_t index)
  {
    if (empty())
    {
      throw std::out_of_range("COMPOSITESHAPE_IS_EMPTY\n");
    }
    if (index >= size_)
    {
      throw std::out_of_range("OUT_OF_RANGE\n");
    }

    return *shps_[index];
  }

  const Shape& CompositeShape::at(size_t index) const
  {
    if (empty())
    {
      throw std::out_of_range("COMPOSITESHAPE_IS_EMPTY\n");
    }
    if (index >= size_)
    {
      throw std::out_of_range("OUT_OF_RANGE\n");
    }

    return *shps_[index];
  }

  Shape& CompositeShape::get(size_t index) noexcept
  {
    return *shps_[index];
  }

  const Shape& CompositeShape::get(size_t index) const noexcept
  {
    return *shps_[index];
  }

  void CompositeShape::remove(size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range("OUT_OF_RANGE\n");
    }

    delete shps_[index];

    for (size_t i = index; i < size_ - 1; i++)
    {
      shps_[i] = shps_[i + 1];
    }

    shps_[size_ - 1] = nullptr;
    size_--;
  }

  void CompositeShape::dropLast()
  {
    remove(size_ - 1);
  }

  void CompositeShape::dropFirst()
  {
    remove(0);
  }

  void CompositeShape::clear() noexcept
  {
    for (size_t i = 0; i < size_; i++)
    {
      delete shps_[i];
      shps_[i] = nullptr;
    }

    delete[] shps_;
    shps_ = nullptr;
    size_ = 0;
    capacity_ = 0;
  }


  size_t CompositeShape::size() const noexcept
  {
    return size_;
  }

  bool CompositeShape::empty() const noexcept
  {
    return size_ == 0;
  }

  void CompositeShape::reserve(size_t new_cap)
  {
    if (new_cap <= capacity_)
    {
      std::cerr << "WARNING: new_cap <= capacity_\n";
      return;
    }

    Shape** new_shps = nullptr;

    new_shps = new Shape*[new_cap]();

    for (size_t i = 0; i < size_; i++)
    {
      new_shps[i] = shps_[i];
    }

    delete[] shps_;

    capacity_ = new_cap;
    shps_ = new_shps;
  }

  void CompositeShape::shrink()
  {
    if (capacity_ == size_)
    {
      return;
    }

    Shape** new_shps = nullptr;

    new_shps = new Shape*[size_]();

    for (size_t i = 0; i < size_; i++)
    {
      new_shps[i] = shps_[i];
    }

    delete[] shps_;

    capacity_ = size_;
    shps_ = new_shps;
  }

  size_t CompositeShape::capacity() const noexcept
  {
    return capacity_;
  }
}
