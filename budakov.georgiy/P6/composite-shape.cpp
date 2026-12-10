#include <stdexcept>
#include "composite-shape.hpp"

namespace budakov
{
  const size_t CAPACITY_FACTOR = 2;

  CompositeShape::CompositeShape(const CompositeShape& other)
  {
    if (other.size_ > 0)
    {
      size_ = other.size_;
      capacity_ = other.capacity_;

      try
      {
        shps_ = new Shape*[capacity_]();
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
    const size_t new_size = other.size_;

    if (other.shps_ != nullptr)
    {
      try
      {
        new_shps = new Shape*[other.capacity_]();
        for (size_t i = 0; i < new_size; i++)
        {
          new_shps[i] = other.shps_[i]->clone();
        }
      }
      catch (...)
      {
        for (size_t i = 0; i < new_size; i++)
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
    size_ = new_size;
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
      throw std::out_of_range("add(): Out of bounds\n");
    }
    if (shape == nullptr)
    {
      throw std::invalid_argument("add(): Given an empty shape\n");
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
    if (empty())
    {
      throw std::out_of_range("last(): the CompositeShape is empty\n");
    }

    return *shps_[size_ - 1];
  }

  const Shape& CompositeShape::last() const
  {
    if (empty())
    {
      throw std::out_of_range("const last(): the CompositeShape is empty\n");
    }

    return *shps_[size_ - 1];
  }

  Shape& CompositeShape::first()
  {
    if (empty())
    {
      throw std::out_of_range("first(): the CompositeShape is empty\n");
    }

    return *shps_[0];
  }

  const Shape& CompositeShape::first() const
  {
    if (empty())
    {
      throw std::out_of_range("first(): the CompositeShape is empty\n");
    }

    return *shps_[0];
  }

  Shape& CompositeShape::at(size_t index)
  {
    if (empty())
    {
      throw std::out_of_range("at(): the CompositeShape is empty\n");
    }
    if (index >= size_)
    {
      throw std::out_of_range("at(): out of bounds\n");
    }

    return *shps_[index];
  }

  const Shape& CompositeShape::at(size_t index) const
  {
    if (empty())
    {
      throw std::out_of_range("at(): the CompositeShape is empty\n");
    }
    if (index >= size_)
    {
      throw std::out_of_range("at(): out of bounds\n");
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
      throw std::out_of_range("remove(): out of bounds\n");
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
    }

    size_ = 0;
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
      return;
    }

    Shape** new_shps = nullptr;
    try
    {
      new_shps = new Shape*[new_cap]();
      for (size_t i = 0; i < size_; i++)
      {
        new_shps[i] = shps_[i];
      }
      delete[] shps_;
    }
    catch (...)
    {
      for (size_t i = 0; i < size_; i++)
      {
        delete new_shps[i];
      }
      delete[] new_shps;

      throw;
    }

    capacity_ = new_cap;
    shps_ = new_shps;
  }

  void CompositeShape::shrink()
  {
    if (capacity_ == size_)
    {
      return;
    }

    const size_t new_cap = size_;

    Shape** new_shps = nullptr;
    try
    {
      new_shps = new Shape*[new_cap]();
      for (size_t i = 0; i < size_; i++)
      {
        new_shps[i] = shps_[i];
      }
      delete[] shps_;
    }
    catch (...)
    {
      for (size_t i = 0; i < size_; i++)
      {
        delete new_shps[i];
      }
      delete[] new_shps;

      throw;
    }
    for (size_t i = 0; i < size_; i++)
    {
      new_shps[i] = shps_[i];
    }
    delete[] shps_;

    capacity_ = new_cap;
    shps_ = new_shps;
  }

  size_t CompositeShape::capacity() const noexcept
  {
    return capacity_;
  }
}
