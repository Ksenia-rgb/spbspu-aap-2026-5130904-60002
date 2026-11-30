#include "composite-shape.hpp"

namespace kazbanov
{
  CompositeShape::CompositeShape():
    shapes_(nullptr),
    size_(0),
    capacity_(0)
  {
  }

  CompositeShape::CompositeShape(const CompositeShape& other):
    shapes_(new Shape*[other.capacity_]()),
    size_(other.size_),
    capacity_(other.capacity_)
  {
    try
    {
      for (size_t i = 0; i < size_; i++)
      {
        shapes_[i] = other.shapes_[i]->clone();
      }
    }
    catch (...)
    {
      clear();
      throw;
    }
  }

  CompositeShape::CompositeShape(CompositeShape&& other) noexcept:
    shapes_(nullptr),
    size_(0),
    capacity_(0)
  {
    swap(other);
  }

  CompositeShape& CompositeShape::operator=(const CompositeShape& other)
  {
    CompositeShape temp(other);
    swap(temp);
    return *this;
  }

  CompositeShape& CompositeShape::operator=(CompositeShape&& other) noexcept
  {
    if (this != &other)
    {
      clear();
      swap(other);
    }
    return *this;
  }

  CompositeShape::~CompositeShape()
  {
    for (size_t i = 0; i < size_; i++)
    {
      delete shapes_[i];
    }
    delete[] shapes_;
  }

  void CompositeShape::preappend(Shape* shape)
  {
    add(0, shape);
  }

  void CompositeShape::append(Shape* shape)
  {
    add(size_, shape);
  }

  void CompositeShape::add(size_t index, Shape* shape)
  {
    if (index > size_)
    {
      throw std::out_of_range("error\n");
    }
    if (shape == nullptr)
    {
      throw std::invalid_argument("error\n");
    }
    if (size_ == capacity_)
    {
      try
      {
        reserve(capacity_ == 0 ? 1 : capacity_ * 2);
      }
      catch (...)
      {
        delete shape;
        throw;
      }
    }
    for (size_t i = size_; i > index; i--)
    {
      shapes_[i] = shapes_[i - 1];
    }
    shapes_[index] = shape;
    size_++;
  }

  void CompositeShape::remove(size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range("error\n");
    }
    delete shapes_[index];
    for (size_t i = index; i < size_ - 1; i++)
    {
      shapes_[i] = shapes_[i + 1];
    }
    size_--;
    shapes_[size_] = nullptr;
  }

  void CompositeShape::dropFirst()
  {
    remove(0);
  }

  void CompositeShape::dropLast()
  {
    remove(size_ - 1);
  }

  void CompositeShape::clear() noexcept
  {
    for (size_t i = 0; i < size_; i++)
    {
      delete shapes_[i];
    }
    delete[] shapes_;
    shapes_ = nullptr;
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
      return;
    }
    Shape** const new_shapes = new Shape*[new_cap];
    for (size_t i = 0; i < size_; i++)
    {
      new_shapes[i] = shapes_[i];
    }
    delete[] shapes_;
    shapes_ = new_shapes;
    capacity_ = new_cap;
  }

  void CompositeShape::shrink()
  {
    if (size_ == capacity_)
    {
      return;
    }
    Shape** new_shapes = nullptr;
    if (size_ > 0)
    {
      new_shapes = new Shape*[size_]();
      for (size_t i = 0; i < size_; i++)
      {
        new_shapes[i] = shapes_[i];
      }
    }
    delete[] shapes_;
    shapes_ = new_shapes;
    capacity_ = size_;
  }

  size_t CompositeShape::capacity() const noexcept
  {
    return capacity_;
  }

  Shape& CompositeShape::first()
  {
    return at(0);
  }

  const Shape& CompositeShape::first() const
  {
    return at(0);
  }

  Shape& CompositeShape::last()
  {
    return at(size_ - 1);
  }

  const Shape& CompositeShape::last() const
  {
    return at(size_ - 1);
  }

  Shape& CompositeShape::at(size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range("error\n");
    }
    return *shapes_[index];
  }

  const Shape& CompositeShape::at(size_t index) const
  {
    if (index >= size_)
    {
      throw std::out_of_range("error\n");
    }
    return *shapes_[index];
  }

  Shape& CompositeShape::get(size_t index) noexcept
  {
    return *shapes_[index];
  }

  const Shape& CompositeShape::get(size_t index) const noexcept
  {
    return *shapes_[index];
  }

  void CompositeShape::swap(CompositeShape& other) noexcept
  {
    std::swap(size_, other.size_);
    std::swap(capacity_, other.capacity_);
    std::swap(shapes_, other.shapes_);
  }
}
