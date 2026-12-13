#include "composite-shape.hpp"
#include <stdexcept>

namespace gorkova
{
  CompositeShape::CompositeShape(const CompositeShape& other)
  {
    if (other.size_ > 0)
    {
      shapes_ = new Shape*[other.size_];
      capacity_ = other.size_;
      try
      {
        for (std::size_t i = 0; i < other.size_; ++i)
        {
          shapes_[i] = other.shapes_[i]->clone();
          ++size_;
        }
      }
      catch (...)
      {
        for (std::size_t i = 0; i < size_; ++i)
        {
          delete shapes_[i];
        }
        delete[] shapes_;
        throw;
      }
    }
  }

  CompositeShape::CompositeShape(CompositeShape&& other) noexcept:
    shapes_(other.shapes_),
    size_(other.size_),
    capacity_(other.capacity_)
  {
    other.shapes_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
  }

  CompositeShape::~CompositeShape()
  {
    clear();
    delete[] shapes_;
  }

  CompositeShape& CompositeShape::operator=(const CompositeShape& other)
  {
    if (this == &other)
    {
      return *this;
    }

    Shape** new_shapes = nullptr;
    std::size_t new_size = 0;
    if (other.size_ > 0)
    {
      new_shapes = new Shape*[other.size_];
      try
      {
        for (std::size_t i = 0; i < other.size_; ++i)
        {
          new_shapes[i] = other.shapes_[i]->clone();
          ++new_size;
        }
      }
      catch (...)
      {
        for (std::size_t i = 0; i < new_size; ++i)
        {
          delete new_shapes[i];
        }
        delete[] new_shapes;
        throw;
      }
    }

    clear();
    delete[] shapes_;

    shapes_ = new_shapes;
    size_ = new_size;
    capacity_ = other.size_;
    return *this;
  }

  CompositeShape& CompositeShape::operator=(CompositeShape&& other) noexcept
  {
    if (this != &other)
    {
      clear();
      delete[] shapes_;
      shapes_ = other.shapes_;
      size_ = other.size_;
      capacity_ = other.capacity_;
      other.shapes_ = nullptr;
      other.size_ = 0;
      other.capacity_ = 0;
    }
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

  void CompositeShape::add(Shape* shape, std::size_t index)
  {
    if (shape == nullptr)
    {
      throw std::invalid_argument("ERROR: CompositeShape::add: shape is null");
    }
    if (index > size_)
    {
      throw std::out_of_range("ERROR: CompositeShape::add: index out of range");
    }

    if (size_ == capacity_)
    {
      std::size_t new_capacity = capacity_ * 2;
      if (new_capacity == 0)
      {
        new_capacity = 1;
      }
      reserve(new_capacity);
    }

    for (std::size_t i = size_; i > index; --i)
    {
      shapes_[i] = shapes_[i - 1];
    }
    shapes_[index] = shape;
    ++size_;
  }

  Shape& CompositeShape::last()
  {
    if (empty())
    {
      throw std::out_of_range("CompositeShape::last: empty");
    }
    return get(size_ - 1);
  }

  const Shape& CompositeShape::last() const
  {
    if (empty())
    {
      throw std::out_of_range("CompositeShape::last: empty");
    }
    return get(size_ - 1);
  }

  Shape& CompositeShape::first()
  {
    if (empty())
    {
      throw std::out_of_range("CompositeShape::first: empty");
    }
    return get(0);
  }

  const Shape& CompositeShape::first() const
  {
    if (empty())
    {
      throw std::out_of_range("CompositeShape::first: empty");
    }
    return get(0);
  }

  Shape& CompositeShape::at(std::size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range("CompositeShape::at: index out of range");
    }
    return get(index);
  }

  const Shape& CompositeShape::at(std::size_t index) const
  {
    if (index >= size_)
    {
      throw std::out_of_range("CompositeShape::at: index out of range");
    }
    return get(index);
  }

  Shape& CompositeShape::get(std::size_t index) noexcept
  {
    return *shapes_[index];
  }

  const Shape& CompositeShape::get(std::size_t index) const noexcept
  {
    return *shapes_[index];
  }

  void CompositeShape::remove(std::size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range("CompositeShape::remove: index out of range");
    }
    delete shapes_[index];
    for (std::size_t i = index; i + 1 < size_; ++i)
    {
      shapes_[i] = shapes_[i + 1];
    }
    --size_;
  }

  void CompositeShape::dropFirst()
  {
    if (empty())
    {
      throw std::out_of_range("CompositeShape::dropFirst: empty");
    }
    remove(0);
  }

  void CompositeShape::dropLast()
  {
    if (empty())
    {
      throw std::out_of_range("CompositeShape::dropLast: empty");
    }
    remove(size_ - 1);
  }

  void CompositeShape::clear() noexcept
  {
    for (std::size_t i = 0; i < size_; ++i)
    {
      delete shapes_[i];
    }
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
  void CompositeShape::reserve(std::size_t new_capacity)
  {
    if (new_capacity <= capacity_)
    {
      return;
    }
    if (new_capacity <= size_)
    {
      throw std::invalid_argument("CompositeShape::reserve: capasity < size");
    }
    Shape** const new_shapes = new Shape*[new_capacity];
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
    if (size_ == 0)
    {
      delete[] shapes_;
      shapes_ = nullptr;
      capacity_ = 0;
      return;
    }
    Shape** const new_shapes = new Shape*[size_];
    for (std::size_t i = 0; i < size_; ++i)
    {
      new_shapes[i] = shapes_[i];
    }
    delete[] shapes_;
    shapes_ = new_shapes;
    capacity_ = size_;
  }

  std::size_t CompositeShape::capacity() const noexcept
  {
    return capacity_;
  }
}
