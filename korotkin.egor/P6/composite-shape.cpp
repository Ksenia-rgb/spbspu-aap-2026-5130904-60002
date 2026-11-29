#include "composite-shape.hpp"

#include <stdexcept>

namespace korotkin
{
  CompositeShape::CompositeShape():
    size_(0),
    shapes_(nullptr)
  {}

  CompositeShape::CompositeShape(const CompositeShape &other):
    size_(other.size_)
  {
    if (!other.shapes_)
    {
      shapes_ = nullptr;
    }
    else
    {
      shapes_ = new Shape *[size_]();

      try
      {
        for (std::size_t i = 0; i < size_; i++)
        {
          shapes_[i] = other.shapes_[i]->clone();
        }
      }
      catch (...)
      {
        for (std::size_t i = 0; i < size_; i++)
        {
          delete shapes_[i];
        }

        delete[] shapes_;

        throw;
      }
    }
  }

  CompositeShape::CompositeShape(CompositeShape &&other) noexcept:
    size_(other.size_),
    shapes_(other.shapes_)
  {
    other.size_ = 0;
    other.shapes_ = nullptr;
  }

  CompositeShape::~CompositeShape()
  {
    clear();
  }

  CompositeShape &CompositeShape::operator=(const CompositeShape &other)
  {
    if (this == &other)
    {
      return *this;
    }

    if (other.empty())
    {
      clear();

      return *this;
    }

    Shape **const temp = new Shape *[other.size_]();

    try
    {
      for (std::size_t i = 0; i < other.size_; i++)
      {
        temp[i] = other.shapes_[i]->clone();
      }
    }
    catch (...)
    {
      for (std::size_t i = 0; i < other.size_; i++)
      {
        delete temp[i];
      }

      delete[] temp;

      throw;
    }

    for (std::size_t i = 0; i < size_; i++)
    {
      delete shapes_[i];
    }

    delete[] shapes_;

    size_ = other.size_;
    shapes_ = temp;

    return *this;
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

    other.size_ = 0;
    other.shapes_ = nullptr;

    return *this;
  }

  void CompositeShape::preappend(const Shape &shape)
  {
    add(shape, 0);
  }

  void CompositeShape::append(const Shape &shape)
  {
    add(shape, size_);
  }

  void CompositeShape::add(const Shape &shape, std::size_t index)
  {
    if (index > size_)
    {
      throw std::out_of_range("ERROR: index must not be greater than size");
    }

    Shape **const temp = new Shape *[size_ + 1]();

    try
    {
      temp[index] = shape.clone();
    }
    catch (...)
    {
      delete[] temp;
      throw;
    }

    for (std::size_t i = 0; i < index; i++)
    {
      temp[i] = shapes_[i];
    }
    for (std::size_t i = index + 1; i < size_ + 1; i++)
    {
      temp[i] = shapes_[i - 1];
    }

    delete[] shapes_;

    size_++;
    shapes_ = temp;
  }

  Shape &CompositeShape::first()
  {
    if (empty())
    {
      throw std::out_of_range("ERROR: composite shape is empty");
    }
    return get(0);
  }

  const Shape &CompositeShape::first() const
  {
    if (empty())
    {
      throw std::out_of_range("ERROR: composite shape is empty");
    }
    return get(0);
  }

  Shape &CompositeShape::last()
  {
    if (empty())
    {
      throw std::out_of_range("ERROR: composite shape is empty");
    }
    return get(size_ - 1);
  }

  const Shape &CompositeShape::last() const
  {
    if (empty())
    {
      throw std::out_of_range("ERROR: composite shape is empty");
    }
    return get(size_ - 1);
  }

  Shape &CompositeShape::at(std::size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range("ERROR: index is out of range");
    }
    return get(index);
  }

  const Shape &CompositeShape::at(std::size_t index) const
  {
    if (index >= size_)
    {
      throw std::out_of_range("ERROR: index is out of range");
    }
    return get(index);
  }

  Shape &CompositeShape::get(std::size_t index)
  {
    return *shapes_[index];
  }

  const Shape &CompositeShape::get(std::size_t index) const
  {
    return *shapes_[index];
  }

  void CompositeShape::remove(std::size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range("ERROR: index is out of range");
    }

    if (size_ == 1)
    {
      delete shapes_[0];
      delete[] shapes_;

      size_ = 0;
      shapes_ = nullptr;
    }
    else
    {
      Shape **const temp = new Shape *[size_ - 1]();

      for (std::size_t i = 0; i < index; i++)
      {
        temp[i] = shapes_[i];
      }

      for (std::size_t i = index; i < size_ - 1; i++)
      {
        temp[i] = shapes_[i + 1];
      }

      delete shapes_[index];
      delete[] shapes_;

      size_--;
      shapes_ = temp;
    }
  }

  void CompositeShape::dropFirst()
  {
    remove(0);
  }

  void CompositeShape::dropLast()
  {
    remove(size_ - 1);
  }

  void CompositeShape::clear()
  {
    for (std::size_t i = 0; i < size_; i++)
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
