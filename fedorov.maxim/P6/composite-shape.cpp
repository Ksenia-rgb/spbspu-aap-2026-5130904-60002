#include "composite-shape.hpp"

#include <stdexcept>

namespace fedorov
{
  CompositeShape::CompositeShape():
    size_(0),
    shapes_(nullptr)
  {}

  CompositeShape::CompositeShape(const CompositeShape& other):
    size_(other.size_)
  {
    shapes_ = new Shape*[size_];

    std::size_t i = 0;
    try
    {
      for (; i < other.size_; i++)
      {
        shapes_[i] = other.shapes_[i]->clone();
      }
    }
    catch (...)
    {
      for (std::size_t j = 0; j < i; j++)
      {
        delete shapes_[j];
      }
      delete[] shapes_;
      throw;
    }
  }

  CompositeShape::CompositeShape(CompositeShape&& other) noexcept:
    size_(other.size_)
  {
    shapes_ = other.shapes_;
    other.shapes_ = nullptr;
    other.size_ = 0;
  }

  CompositeShape& CompositeShape::operator=(const CompositeShape& other)
  {
    if (&other == this)
    {
      return *this;
    }

    Shape** const new_shapes = new Shape*[other.size_];

    std::size_t i = 0;
    try
    {
      for (; i < other.size_; i++)
      {
        new_shapes[i] = other.shapes_[i]->clone();
      }
    }
    catch (...)
    {
      for (std::size_t j = 0; j < i; j++)
      {
        delete new_shapes[j];
      }
      delete[] new_shapes;
      throw;
    }

    clear();
    shapes_ = new_shapes;
    size_ = other.size_;

    return *this;
  }

  CompositeShape& CompositeShape::operator=(CompositeShape&& other) noexcept
  {
    if (&other == this)
    {
      return *this;
    }

    clear();
    shapes_ = other.shapes_;
    other.shapes_ = nullptr;

    size_ = other.size_;
    other.size_ = 0;

    return *this;
  }

  CompositeShape::~CompositeShape()
  {
    clear();
  }

  void CompositeShape::preappend(const Shape& shape)
  {
    add(shape, 0);
  }

  void CompositeShape::append(const Shape& shape)
  {
    add(shape, size_);
  }

  void CompositeShape::add(const Shape& shape, const std::size_t pos)
  {
    if (pos > size_)
    {
      throw std::out_of_range("Position must be pos<=size");
    }
    Shape** const new_shapes = new Shape*[size_ + 1];

    for (std::size_t i = 0; i < pos; i++)
    {
      new_shapes[i] = shapes_[i];
    }

    try
    {
      new_shapes[pos] = shape.clone();
    }
    catch (...)
    {
      delete[] new_shapes;
      throw;
    }

    for (std::size_t i = pos + 1; i < size_ + 1; i++)
    {
      new_shapes[i] = shapes_[i - 1];
    }

    delete[] shapes_;
    shapes_ = new_shapes;

    size_++;
  }

  Shape& CompositeShape::first()
  {
    if (this->empty())
    {
      throw std::out_of_range("Shapes list is empty");
    }
    return get(0);
  }

  const Shape& CompositeShape::first() const
  {
    if (this->empty())
    {
      throw std::out_of_range("Shapes list is empty");
    }
    return get(0);
  }

  Shape& CompositeShape::last()
  {
    if (this->empty())
    {
      throw std::out_of_range("Shapes list is empty");
    }
    return get(size_ - 1);
  }

  const Shape& CompositeShape::last() const
  {
    if (this->empty())
    {
      throw std::out_of_range("Shapes list is empty");
    }
    return get(size_ - 1);
  }

  void CompositeShape::remove(const std::size_t pos)
  {
    if (pos >= size_)
    {
      throw std::out_of_range("Position must be pos<size");
    }
    if (size_ == 1)
    {
      delete shapes_[0];
      delete[] shapes_;
      shapes_ = nullptr;
      size_ = 0;

      return;
    }

    Shape** const new_shapes = new Shape*[size_ - 1];

    for (std::size_t i = 0; i < pos; i++)
    {
      new_shapes[i] = shapes_[i];
    }

    for (std::size_t i = pos + 1; i < size_; i++)
    {
      new_shapes[i - 1] = shapes_[i];
    }

    delete shapes_[pos];
    delete[] shapes_;
    shapes_ = new_shapes;

    size_--;
  }

  void CompositeShape::dropFirst()
  {
    remove(0);
  }

  void CompositeShape::dropLast()
  {
    remove(size_ - 1);
  }

  Shape& CompositeShape::at(std::size_t pos)
  {
    if (pos >= size_)
    {
      throw std::out_of_range("Position must be pos<size_");
    }
    return get(pos);
  }

  const Shape& CompositeShape::at(std::size_t pos) const
  {
    if (pos >= size_)
    {
      throw std::out_of_range("Position must be pos<size_");
    }
    return get(pos);
  }

  const Shape& CompositeShape::get(const std::size_t pos) const noexcept
  {
    return *shapes_[pos];
  }

  Shape& CompositeShape::get(const std::size_t pos) noexcept
  {
    return *shapes_[pos];
  }

  void CompositeShape::clear() noexcept
  {
    for (std::size_t i = 0; i < size_; i++)
    {
      delete shapes_[i];
    }
    delete[] shapes_;
    shapes_ = nullptr;
    size_ = 0;
  }

  std::size_t CompositeShape::size() const noexcept
  {
    return size_;
  }

  bool CompositeShape::empty() const noexcept
  {
    return size_ == 0;
  }
}
