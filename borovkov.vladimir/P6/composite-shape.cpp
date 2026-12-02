#include "composite-shape.hpp"

#include <cstddef>
#include <stdexcept>

namespace borovkov
{
  CompositeShape::CompositeShape():
    data_(nullptr),
    len_(0)
  {}

  CompositeShape::CompositeShape(const CompositeShape& other):
    data_(nullptr),
    len_(other.len_)
  {
    size_t i = 0;
    try
    {
      data_ = new Shape*[len_];
      for (; i < len_; i++)
      {
        data_[i] = other.data_[i]->clone();
      }
    }
    catch (const std::exception&)
    {
      for (size_t j = 0; j < i; j++)
      {
        delete data_[j];
      }
      delete[] data_;
      throw;
    }
  }

  CompositeShape::CompositeShape(CompositeShape&& other) noexcept:
    data_(nullptr),
    len_(other.len_)
  {
    data_ = other.data_;

    other.len_ = 0;
    other.data_ = nullptr;
  }

  CompositeShape& CompositeShape::operator=(const CompositeShape& other)
  {
    if (this == &other)
    {
      return *this;
    }

    Shape** new_data = nullptr;
    if (other.len_ > 0)
    {
      new_data = new Shape*[other.len_];
      size_t i = 0;
      try
      {
        for (; i < other.len_; ++i)
        {
          new_data[i] = other.data_[i]->clone();
        }
      }
      catch (...)
      {
        for (size_t j = 0; j < i; ++j)
        {
          delete new_data[j];
        }
        delete[] new_data;
        throw;
      }
    }

    clear();
    data_ = new_data;
    len_ = other.len_;
    return *this;
  }

  CompositeShape& CompositeShape::operator=(CompositeShape&& other) noexcept
  {
    if (this == &other)
    {
      return *this;
    }

    clear();

    len_ = other.len_;
    data_ = other.data_;

    other.len_ = 0;
    other.data_ = nullptr;
    return *this;
  }

  CompositeShape::~CompositeShape()
  {
    clear();
  }

  Shape* CompositeShape::clone() const
  {
    return new CompositeShape(*this);
  }

  double CompositeShape::getArea() const
  {
    double res = 0;
    for (size_t i = 0; i < len_; i++)
    {
      res += data_[i]->getArea();
    }
    return res;
  }

  rectangle_t CompositeShape::getFrameRect() const
  {
    if (!data_ || len_ == 0)
    {
      throw std::invalid_argument("Empty shapes array");
    }

    const double divisor = 2.0;

    rectangle_t rect = data_[0]->getFrameRect();
    double min_x = rect.pos.x - rect.width / divisor;
    double max_x = rect.pos.x + rect.width / divisor;
    double min_y = rect.pos.y - rect.height / divisor;
    double max_y = rect.pos.y + rect.height / divisor;

    for (size_t i = 0; i < len_; i++)
    {
      rect = data_[i]->getFrameRect();
      const double left = rect.pos.x - rect.width / divisor;
      const double right = rect.pos.x + rect.width / divisor;
      const double bottom = rect.pos.y - rect.height / divisor;
      const double top = rect.pos.y + rect.height / divisor;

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
    return {max_x - min_x, max_y - min_y, {(min_x + max_x) / divisor, (min_y + max_y) / divisor}};
  }

  void CompositeShape::move(const point_t& new_pos)
  {
    for (size_t i = 0; i < len_; i++)
    {
      data_[i]->move(new_pos);
    }
  }

  void CompositeShape::move(double x, double y)
  {
    for (size_t i = 0; i < len_; i++)
    {
      data_[i]->move(x, y);
    }
  }

  void CompositeShape::scale(double factor)
  {
    scale(factor, getFrameRect().pos);
  }

  void CompositeShape::scale(double factor, const point_t& scale_center)
  {
    if (factor <= 0.0)
    {
      throw std::invalid_argument("Incorrect factor!!!");
    }
    const point_t center = scale_center;
    for (size_t i = 0; i < len_; i++)
    {
      const point_t shape_pos = data_[i]->getFrameRect().pos;
      const double new_x = center.x + (shape_pos.x - center.x) * factor;
      const double new_y = center.y + (shape_pos.y - center.y) * factor;

      data_[i]->scale(factor);
      data_[i]->move({new_x, new_y});
    }
  }

  void CompositeShape::preappend(Shape* shape)
  {
    if (!shape)
    {
      throw std::invalid_argument("Incorrect input!!!");
    }
    Shape** const new_data = new Shape*[len_ + 1];

    new_data[0] = shape;
    for (size_t i = 1; i < len_ + 1; i++)
    {
      new_data[i] = data_[i - 1];
    }

    len_++;
    delete[] data_;
    data_ = new_data;
  }

  void CompositeShape::append(Shape* shape)
  {
    if (!shape)
    {
      throw std::invalid_argument("Incorrect input!!!");
    }
    Shape** const new_data = new Shape*[len_ + 1];

    new_data[len_] = shape;
    for (size_t i = 0; i < len_; i++)
    {
      new_data[i] = data_[i];
    }

    len_++;
    delete[] data_;
    data_ = new_data;
  }

  void CompositeShape::add(Shape* shape, size_t pos)
  {
    if (!shape || pos > len_)
    {
      throw std::invalid_argument("Incorrect input!!!");
    }
    Shape** const new_data = new Shape*[len_ + 1];

    new_data[pos] = shape;
    for (size_t i = 0; i < pos; i++)
    {
      new_data[i] = data_[i];
    }
    for (size_t i = pos + 1; i < len_ + 1; i++)
    {
      new_data[i] = data_[i - 1];
    }

    len_++;
    delete[] data_;
    data_ = new_data;
  }

  const Shape& CompositeShape::last() const
  {
    if (len_ == 0)
    {
      throw std::invalid_argument("Empty composite shape");
    }
    return *data_[len_ - 1];
  }

  const Shape& CompositeShape::first() const
  {
    if (len_ == 0)
    {
      throw std::invalid_argument("Empty composite shape");
    }
    return *data_[0];
  }

  const Shape& CompositeShape::at(size_t pos) const
  {
    return get(pos);
  }

  const Shape& CompositeShape::get(size_t pos) const
  {
    if (pos >= len_)
    {
      throw std::invalid_argument("Incorrect input position!!!");
    }
    return *data_[pos];
  }

  void CompositeShape::remove(size_t pos)
  {
    if (pos >= len_)
    {
      throw std::invalid_argument("Incorrect input!!!");
    }
    if (len_ == 1)
    {
      delete data_[len_ - 1];
      len_ -= 1;
      delete[] data_;
      data_ = nullptr;
      return;
    }
    Shape** const new_data = new Shape*[len_ - 1];

    for (size_t i = 0; i < pos; i++)
    {
      new_data[i] = data_[i];
    }
    for (size_t i = pos; i < len_ - 1; i++)
    {
      new_data[i] = data_[i + 1];
    }

    len_ -= 1;
    delete data_[pos];
    delete[] data_;
    data_ = new_data;
  }

  void CompositeShape::dropFirst()
  {
    remove(0);
  }

  void CompositeShape::dropLast()
  {
    remove(len_ - 1);
  }

  void CompositeShape::clear() noexcept
  {
    for (size_t i = 0; i < len_; i++)
    {
      delete data_[i];
    }
    delete[] data_;
    data_ = nullptr;
    len_ = 0;
  }

  size_t CompositeShape::size() const noexcept
  {
    return len_;
  }

  bool CompositeShape::empty() const noexcept
  {
    return len_ == 0;
  }
}
