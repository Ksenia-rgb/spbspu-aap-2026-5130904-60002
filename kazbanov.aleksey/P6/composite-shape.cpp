#include "composite-shape.hpp"

namespace kazbanov
{
  compositeShape::compositeShape():
    size_(0),
    capacity_(0),
    shapes_(nullptr)
  {
  }

  compositeShape::compositeShape(const compositeShape& other):
    size_(other.size_),
    capacity_(other.capacity_),
    shapes_(new Shape*[capacity_]())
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

  compositeShape::compositeShape(compositeShape&& other) noexcept:
    size_(0),
    capacity_(0),
    shapes_(nullptr)
  {
    swap(other);
  }

  compositeShape& compositeShape::operator=(const compositeShape& other)
  {
    compositeShape temp(other);
    swap(temp);
    return *this;
  }

  compositeShape& compositeShape::operator=(compositeShape&& other) noexcept
  {
    if (this != &other)
    {
      clear();
      swap(other);
    }
    return *this;
  }

  compositeShape::~compositeShape()
  {
    for (size_t i = 0; i < size_; i++)
    {
      delete shapes_[i];
    }
    delete[] shapes_;
  }

  void compositeShape::preappend(Shape* shape)
  {
    add(0, shape);
  }

  void compositeShape::append(Shape* shape)
  {
    add(size_, shape);
  }

  void compositeShape::add(size_t index, Shape* shape)
  {
    if (index >= size_ || shape == nullptr)
    {
      throw std::out_of_range("error\n");
    }
    if (size_ == capacity_)
    {
      reserve(capacity_ + 1);
    }
    for (size_t i = size_; i > index; i--)
    {
      shapes_[i] = shapes_[i - 1];
    }
    shapes_[index] = shape;
    size_++;
  }

  void compositeShape::remove(size_t index)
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

  void compositeShape::dropFirst()
  {
    remove(0);
  }

  void compositeShape::dropLast()
  {
    remove(size_ - 1);
  }

  void compositeShape::clear() noexcept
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

  size_t compositeShape::size() const noexcept
  {
    return size_;
  }

  bool compositeShape::empty() const noexcept
  {
    return size_ == 0;
  }

  void compositeShape::reserve(size_t new_cap)
  {
    Shape** new_shapes = new Shape*[new_cap];
    for (size_t i = 0; i < size_; i++)
    {
      new_shapes[i] = shapes_[i];
    }
    delete[] shapes_;
    shapes_ = new_shapes;
    capacity_ = new_cap;
  }

  void compositeShape::shrink()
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

  size_t compositeShape::capacity() const noexcept
  {
    return capacity_;
  }

  Shape& compositeShape::first()
  {
    return at(0);
  }

  const Shape& compositeShape::first() const
  {
    return at(0);
  }

  Shape& compositeShape::last()
  {
    return at(size_ - 1);
  }

  const Shape& compositeShape::last() const
  {
    return at(size_ - 1);
  }

  Shape& compositeShape::at(size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range("error\n");
    }
    return *shapes_[index];
  }

  const Shape& compositeShape::at(size_t index) const
  {
    if (index >= size_)
    {
      throw std::out_of_range("error\n");
    }
    return *shapes_[index];
  }

  Shape& compositeShape::get(size_t index) noexcept
  {
    return *shapes_[index];
  }

  const Shape& compositeShape::get(size_t index) const noexcept
  {
    return *shapes_[index];
  }

  void compositeShape::swap(compositeShape& other) noexcept
  {
    std::swap(size_, other.size_);
    std::swap(capacity_, other.capacity_);
    std::swap(shapes_, other.shapes_);
  }
}
