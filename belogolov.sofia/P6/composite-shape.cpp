#include "composite-shape.hpp"
#include <stdexcept>

namespace belogolov
{
  CompositeShape::CompositeShape():
    size_(0),
    shapes_(nullptr)
  {}

  CompositeShape::~CompositeShape()
  {
    clear();
  }

  CompositeShape::CompositeShape(const CompositeShape &other):
    size_(other.size_),
    shapes_(new Shape *[size_])
  {
    std::size_t count = 0;
    try
    {
      for (std::size_t i = 0; i < size_; ++i)
      {
        shapes_[i] = other.shapes_[i]->clone();
        count++;
      }
    }
    catch (...)
    {
      for (std::size_t i = 0; i < count; ++i)
      {
        delete shapes_[i];
      }
      delete[] shapes_;
      throw;
    }
  }

  CompositeShape::CompositeShape(CompositeShape &&other) noexcept:
    size_(other.size_),
    shapes_(other.shapes_)
  {
    other.shapes_ = nullptr;
    other.size_ = 0;
  }

  CompositeShape &CompositeShape::operator=(CompositeShape &&other) noexcept
  {
    if (this == &other)
    {
      return *this;
    }
    clear();
    size_ = other.size_;
    shapes_ = other.shapes_;

    other.shapes_ = nullptr;
    other.size_ = 0;

    return *this;
  }

  CompositeShape &CompositeShape::operator=(const CompositeShape &other)
  {
    if (this == &other)
    {
      return *this;
    }

    Shape **new_shapes = nullptr;
    if (other.size_ > 0)
    {
      new_shapes = new Shape *[other.size_];
      std::size_t count = 0;
      try
      {
        for (std::size_t i = 0; i < other.size_; ++i)
        {
          new_shapes[i] = other.shapes_[i]->clone();
          count++;
        }
      }
      catch (...)
      {
        for (std::size_t i = 0; i < count; ++i)
        {
          delete new_shapes[i];
        }
        delete[] new_shapes;
        throw;
      }
    }
    clear();
    shapes_ = new_shapes;
    size_ = other.size_;
    return *this;
  }

  void CompositeShape::add(std::size_t index, Shape *shape)
  {
    if (index > size_)
    {
      throw std::out_of_range("ERROR: index out of range");
    }
    const Shape **new_shapes = new Shape *[size_ + 1];
    for (std::size_t i = 0; i < index; ++i)
    {
      new_shapes[i] = shapes_[i];
    }
    new_shapes[index] = shape;
    for (std::size_t i = index; i < size_; ++i)
    {
      new_shapes[i + 1] = shapes_[i];
    }
    delete[] shapes_;
    shapes_ = new_shapes;
    size_++;
  }

  void CompositeShape::preappend(Shape *shape)
  {
    add(0, shape);
  }

  void CompositeShape::append(Shape *shape)
  {
    add(size_, shape);
  }

  Shape &CompositeShape::first()
  {
    return *shapes_[0];
  }

  const Shape &CompositeShape::first() const
  {
    return *shapes_[0];
  }

  Shape &CompositeShape::last()
  {
    return *shapes_[size_ - 1];
  }

  const Shape &CompositeShape::last() const
  {
    return *shapes_[size_ - 1];
  }

  Shape &CompositeShape::get(std::size_t index)
  {
    return *shapes_[index];
  }

  const Shape &CompositeShape::get(std::size_t index) const
  {
    return *shapes_[index];
  }

  Shape &CompositeShape::at(std::size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range("ERROR: index out of range");
    }
    return *shapes_[index];
  }

  const Shape &CompositeShape::at(std::size_t index) const
  {
    if (index >= size_)
    {
      throw std::out_of_range("ERROR: index out of range");
    }
    return *shapes_[index];
  }

  void CompositeShape::remove(std::size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range("ERROR: index out of range");
    }
    delete shapes_[index];
    for (std::size_t i = index + 1; i < size_; ++i)
    {
      shapes_[i - 1] = shapes_[i];
    }
    --size_;
  }

  void CompositeShape::dropFirst()
  {
    if (empty())
    {
      throw std::out_of_range("ERROR: composite shape is empty");
    }
    remove(0);
  }

  void CompositeShape::dropLast()
  {
    if (empty())
    {
      throw std::out_of_range("ERROR: composite shape is empty");
    }
    remove(size_ - 1);
  }

  void CompositeShape::clear()
  {
    for (std::size_t i = 0; i < size_; ++i)
    {
      delete shapes_[i];
    }
    delete[] shapes_;
    shapes_ = nullptr;
    size_ = 0;
  }

  std::size_t CompositeShape::size() const
  {
    return size_;
  }

  bool CompositeShape::empty() const
  {
    return size_ == 0;
  }
}
