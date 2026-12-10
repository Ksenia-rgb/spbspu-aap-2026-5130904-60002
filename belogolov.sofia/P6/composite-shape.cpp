#include "composite-shape.hpp"
#include <stdexcept>

namespace belogolov
{
  CompositeShape::CompositeShape():
    size_(0),
    capacity_(0),
    shapes_(nullptr)
  {}

  CompositeShape::~CompositeShape()
  {
    clear();
  }

  CompositeShape::CompositeShape(const CompositeShape &other):
    size_(other.size_),
    capacity_(other.capacity_),
    shapes_(new Shape *[capacity_])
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
    capacity_(other.capacity_),
    shapes_(other.shapes_)
  {
    other.shapes_ = nullptr;
    other.capacity_ = 0;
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
    capacity_ = other.capacity_;
    shapes_ = other.shapes_;

    other.shapes_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;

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
    capacity_ = other.size_;
    return *this;
  }

  void CompositeShape::add(std::size_t index, Shape *shape)
  {
    if (shape == nullptr)
    {
      throw std::invalid_argument("ERROR: shape is null");
    }
    if (index > size_)
    {
      throw std::out_of_range("ERROR: index out of range");
    }
    if (size_ == capacity_)
    {
      reserve(capacity_ == 0 ? 1 : capacity_ * 2);
    }
    for (std::size_t i = size_; i > index; --i)
    {
      shapes_[i] = shapes_[i - 1];
    }
    shapes_[index] = shape;
    ++size_;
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
    if (empty())
    {
      throw std::out_of_range("ERROR: composite shape is empty");
    }
    return *shapes_[0];
  }

  const Shape &CompositeShape::first() const
  {
    if (empty())
    {
      throw std::out_of_range("ERROR: composite shape is empty");
    }
    return *shapes_[0];
  }

  Shape &CompositeShape::last()
  {
    if (empty())
    {
      throw std::out_of_range("ERROR: composite shape is empty");
    }
    return *shapes_[size_ - 1];
  }

  const Shape &CompositeShape::last() const
  {
    if (empty())
    {
      throw std::out_of_range("ERROR: composite shape is empty");
    }
    return *shapes_[size_ - 1];
  }

  Shape &CompositeShape::get(std::size_t index) noexcept
  {
    return *shapes_[index];
  }

  const Shape &CompositeShape::get(std::size_t index) const noexcept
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
    shapes_[size_] = nullptr;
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

  void CompositeShape::clear() noexcept
  {
    for (std::size_t i = 0; i < size_; ++i)
    {
      delete shapes_[i];
    }
    delete[] shapes_;
    shapes_ = nullptr;
    size_ = 0;
    capacity_ = 0;
  }

  std::size_t CompositeShape::size() const noexcept
  {
    return size_;
  }

  bool CompositeShape::empty() const noexcept
  {
    return size_ == 0;
  }
  size_t CompositeShape::capacity() const noexcept
  {
    return capacity_;
  }
  void CompositeShape::reserve(std::size_t new_capacity)
  {
    if (new_capacity <= capacity_)
    {
      return;
    }
    Shape **const new_shapes = new Shape *[new_capacity];
    for (std::size_t i = 0; i < size_; ++i)
    {
      new_shapes[i] = shapes_[i];
    }
    delete[] shapes_;
    shapes_ = new_shapes;
    capacity_ = new_capacity;
  }
  void CompositeShape::shrink()
  {
    if (size_ == capacity_)
    {
      return;
    }
    Shape **new_shapes = nullptr;
    if (size_ > 0)
    {
      new_shapes = new Shape *[size_];
      for (std::size_t i = 0; i < size_; ++i)
      {
        new_shapes[i] = shapes_[i];
      }
    }
    delete[] shapes_;
    shapes_ = new_shapes;
    capacity_ = size_;
  }
}
