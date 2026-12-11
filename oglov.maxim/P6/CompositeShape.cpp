#include "CompositeShape.hpp"
#include <stdexcept>

namespace oglov
{
  CompositeShape::CompositeShape(const CompositeShape& oth):
    capacity_(oth.capacity_),
    size_(oth.size_),
    shapes_(new Shape*[capacity_]())
  {
    try
    {
      for (size_t i = 0; i < size_; i++)
      {
        shapes_[i] = oth.shapes_[i]->clone();
      }
    }
    catch (...)
    {
      for (size_t i = 0; i < size_; i++)
      {
        delete shapes_[i];
      }
      delete[] shapes_;
      throw;
    }
  }
  CompositeShape::CompositeShape(size_t capacity):
    capacity_(capacity),
    size_(0),
    shapes_(capacity ? new Shape*[capacity]() : nullptr)
  {}
  CompositeShape& CompositeShape::operator=(const CompositeShape& oth)
  {
    if (this != &oth)
    {
      Shape** new_data = nullptr;
      try
      {
        new_data = new Shape*[oth.capacity_]();
      }
      catch (...)
      {
        throw;
      }

      for (size_t i = 0; i < oth.size_; i++)
      {
        try
        {
          new_data[i] = oth.shapes_[i]->clone();
        }
        catch (...)
        {
          for (size_t j = 0; j < i; j++)
          {
            delete new_data[j];
          }
          delete[] new_data;
          throw;
        }
      }
      clear();
      delete[] shapes_;
      shapes_ = new_data;
      size_ = oth.size_;
      capacity_ = oth.capacity_;
    }
    return *this;
  }
  CompositeShape::CompositeShape(CompositeShape&& oth) noexcept:
    capacity_(oth.capacity_),
    size_(oth.size_),
    shapes_(oth.shapes_)
  {
    oth.shapes_ = nullptr;
    oth.size_ = 0;
    oth.capacity_ = 0;
  }
  CompositeShape& CompositeShape::operator=(CompositeShape&& oth) noexcept
  {
    if (this != &oth)
    {
      clear();
      delete[] shapes_;

      shapes_ = oth.shapes_;
      size_ = oth.size_;
      capacity_ = oth.capacity_;

      oth.shapes_ = 0;
      oth.size_ = 0;
      oth.capacity_ = 0;
    }
    return *this;
  }

  double CompositeShape::getArea() const
  {
    double sum_area = 0.0;
    for (size_t i = 0; i < size_; i++)
    {
      sum_area += shapes_[i]->getArea();
    }
    return sum_area;
  }
  rectangle_t CompositeShape::getFrameRect() const
  {
    checkNotEmpty();
    const double half = 0.5;
    rectangle_t init = shapes_[0]->getFrameRect();
    double min_x = init.pos.x - init.width * half;
    double max_x = init.pos.x + init.width * half;
    double min_y = init.pos.y - init.height * half;
    double max_y = init.pos.y + init.height * half;

    for (size_t i = 1; i < size_; ++i)
    {
      init = shapes_[i]->getFrameRect();
      const double left = init.pos.x - init.width * half;
      const double right = init.pos.x + init.width * half;
      const double bottom = init.pos.y - init.height * half;
      const double top = init.pos.y + init.height * half;

      if (left < min_x)
      {
        min_x = left;
      }
      if (right > max_x)
      {
        max_x = right;
      }
      if (bottom < min_y)
      {
        min_y = bottom;
      }
      if (top > max_y)
      {
        max_y = top;
      }
    }

    return rectangle_t{max_x - min_x, max_y - min_y, {(max_x + min_x) * half, (max_y + min_y) * half}};
  }
  void CompositeShape::move(double dx, double dy)
  {
    for (size_t i = 0; i < size_; ++i)
    {
      shapes_[i]->move(dx, dy);
    }
  }

  void CompositeShape::move(const point_t& point)
  {
    const point_t center = getFrameRect().pos;
    const double dx = point.x - center.x;
    const double dy = point.y - center.y;
    for (size_t i = 0; i < size_; ++i)
    {
      shapes_[i]->move(dx, dy);
    }
  }

  void CompositeShape::scale(double k)
  {
    const point_t center = getFrameRect().pos;
    for (size_t i = 0; i < size_; ++i)
    {
      const rectangle_t frame = shapes_[i]->getFrameRect();
      const double dx = frame.pos.x - center.x;
      const double dy = frame.pos.y - center.y;
      shapes_[i]->scale(k);
      shapes_[i]->move(dx * k - dx, dy * k - dy);
    }
  }
  Shape* CompositeShape::clone() const
  {
    return new CompositeShape(*this);
  }
  void CompositeShape::append(const Shape* shape)
  {
    if (size_ + 1 > capacity_)
    {
      throw std::out_of_range("Out of capacity of shape's array");
    }
    shapes_[size_] = shape->clone();
    size_++;
  }
  void CompositeShape::preappend(const Shape* shape)
  {
    if (size_ + 1 > capacity_)
    {
      throw std::out_of_range("Out of capacity of shape's array");
    }
    for (size_t i = size_; i > 0; i--)
    {
      shapes_[i] = shapes_[i - 1];
    }
    shapes_[0] = shape->clone();
    size_++;
  }
  void CompositeShape::add(const Shape* shape, size_t pos)
  {
    if (size_ + 1 > capacity_)
    {
      throw std::out_of_range("Out of capacity of shape's array");
    }
    if (size_ >= pos)
    {
      try
      {
        Shape* const copy = shape->clone();
        for (size_t i = size_; i > pos; i--)
        {
          shapes_[i] = shapes_[i - 1];
        }
        shapes_[pos] = copy;
        size_++;
      }
      catch (...)
      {
        throw;
      }
    }
    else
    {
      throw std::out_of_range("Position is out of range");
    }
  }

  void CompositeShape::checkNotEmpty() const
  {
    if (empty())
    {
      throw std::out_of_range("CompositeShape is empty");
    }
  }
  Shape& CompositeShape::last()
  {
    checkNotEmpty();
    return *shapes_[size_ - 1];
  }
  const Shape& CompositeShape::last() const
  {
    checkNotEmpty();
    return *shapes_[size_ - 1];
  }
  Shape& CompositeShape::first()
  {
    checkNotEmpty();
    return *shapes_[0];
  }
  const Shape& CompositeShape::first() const
  {
    checkNotEmpty();
    return *shapes_[0];
  }
  Shape& CompositeShape::at(size_t pos)
  {
    if (pos >= size_)
    {
      throw std::invalid_argument("");
    }
    return *shapes_[pos];
  }
  const Shape& CompositeShape::at(size_t pos) const
  {
    if (pos >= size_)
    {
      throw std::invalid_argument("");
    }
    return *shapes_[pos];
  }
  Shape& CompositeShape::get(size_t pos)
  {
    return *shapes_[pos];
  }
  const Shape& CompositeShape::get(size_t pos) const
  {
    return *shapes_[pos];
  }
  void CompositeShape::remove(size_t pos)
  {
    if (pos >= size_)
    {
      throw std::invalid_argument("");
    }
    delete shapes_[pos];
    for (size_t i = pos; i < size_ - 1; i++)
    {
      shapes_[i] = shapes_[i + 1];
    }
    size_--;
  }
  void CompositeShape::dropFirst() noexcept
  {
    checkNotEmpty();
    delete shapes_[0];
    for (size_t i = 0; i < size_ - 1; i++)
    {
      shapes_[i] = shapes_[i + 1];
    }
    size_--;
  }
  void CompositeShape::dropLast() noexcept
  {
    checkNotEmpty();
    if (shapes_[size_ - 1] != nullptr)
    {
      delete shapes_[size_ - 1];
      shapes_[size_ - 1] = nullptr;
    }
    size_--;
  }
  void CompositeShape::clear() noexcept
  {
    for (size_t i = 0; i < size_; i++)
    {
      if (shapes_[i] != nullptr)
      {
        delete shapes_[i];
        shapes_[i] = nullptr;
      }
    }
    size_ = 0;
  }
  size_t CompositeShape::size() const
  {
    return size_;
  }
  bool CompositeShape::empty() const
  {
    return size_ == 0;
  }
  size_t CompositeShape::capacity() const
  {
    return capacity_;
  }
  void CompositeShape::reserve(int a)
  {
    if (a < 0)
    {
      throw std::invalid_argument("Negative capacity");
    }
    if (a <= static_cast< int >(capacity_))
    {
      return;
    }
    Shape** const new_data = new Shape*[a]();
    for (size_t i = 0; i < size_; i++)
    {
      new_data[i] = shapes_[i];
    }
    delete[] shapes_;
    shapes_ = new_data;
    capacity_ = static_cast< size_t >(a);
  }
  CompositeShape::~CompositeShape()
  {
    clear();
    delete[] shapes_;
  }
}
