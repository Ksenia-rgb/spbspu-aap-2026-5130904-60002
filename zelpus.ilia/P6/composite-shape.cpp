#include "composite-shape.hpp"
#include <stdexcept>
namespace zelpus {
  CompositeShape::CompositeShape():
    shapes_(nullptr),
    size_(0)
  {}

  CompositeShape::~CompositeShape()
  {
    clear();
  }

  CompositeShape::CompositeShape(const CompositeShape &other)
  {
    size_ = other.size_;
    shapes_ = new Shape *[size_];
    size_t cnt = 0;
    try {
      for (size_t i = 0; i < size_; i++) {
        shapes_[i] = other.shapes_[i]->clone();
        ++cnt;
      }
    } catch (...) {
      for (size_t i = 0; i < cnt; i++) {
        delete shapes_[i];
      }
      delete[] shapes_;
      throw;
    }
  }

  CompositeShape::CompositeShape(CompositeShape &&other) noexcept:
    shapes_(other.shapes_),
    size_(other.size_)
  {
    other.shapes_ = nullptr;
    other.size_ = 0;
  }

  CompositeShape &CompositeShape::operator=(CompositeShape &&other) noexcept
  {
    if (this == &other) {
      return *this;
    }
    clear();
    shapes_ = other.shapes_;
    size_ = other.size_;

    other.shapes_ = nullptr;
    other.size_ = 0;

    return *this;
  }

  CompositeShape &CompositeShape::operator=(const CompositeShape &other)
  {
    if (this == &other) {
      return *this;
    }
    Shape **new_shapes = nullptr;
    if (other.size_ > 0) {
      new_shapes = new Shape *[other.size_];
      size_t cnt = 0;
      try {
        for (size_t i = 0; i < other.size_; ++i) {
          new_shapes[i] = other.shapes_[i]->clone();
          ++cnt;
        }
      } catch (...) {
        for (size_t j = 0; j < cnt; ++j) {
          delete new_shapes[j];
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

  void CompositeShape::add(size_t index, Shape *shape)
  {
    if (index > size_) {
      throw std::out_of_range("index out of range");
    }
    if (!shape) {
      throw std::invalid_argument("invalid shape");
    }
    const size_t new_size = size_ + 1;
    Shape **const new_shapes = new Shape *[new_size];
    for (size_t i = 0; i < index; i++) {
      new_shapes[i] = shapes_[i];
    }
    new_shapes[index] = shape;
    for (size_t i = index; i < size_; i++) {
      new_shapes[i + 1] = shapes_[i];
    }
    delete[] shapes_;
    shapes_ = new_shapes;
    size_ = new_size;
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
    return at(0);
  }

  const Shape &CompositeShape::first() const
  {
    return at(0);
  }

  Shape &CompositeShape::last()
  {
    if (size_ == 0) {
      throw std::out_of_range("no shapes");
    }
    return at(size_ - 1);
  }

  const Shape &CompositeShape::last() const
  {
    if (size_ == 0) {
      throw std::out_of_range("no shapes");
    }
    return at(size_ - 1);
  }

  Shape &CompositeShape::at(size_t index)
  {
    if (index >= size_) {
      throw std::out_of_range("index is out of range");
    }
    return *shapes_[index];
  }

  const Shape &CompositeShape::at(size_t index) const
  {
    if (index >= size_) {
      throw std::out_of_range("index out of range");
    }
    return *shapes_[index];
  }

  Shape &CompositeShape::get(size_t index) noexcept
  {
    return *shapes_[index];
  }

  const Shape &CompositeShape::get(size_t index) const noexcept
  {
    return *shapes_[index];
  }

  void CompositeShape::remove(size_t index)
  {
    if (index >= size_) {
      throw std::out_of_range("index is out of range");
    }
    delete shapes_[index];
    for (size_t i = index + 1; i < size_; i++) {
      shapes_[i - 1] = shapes_[i];
    }
    size_--;
  }

  void CompositeShape::dropFirst()
  {
    remove(0);
  }

  void CompositeShape::dropLast()
  {
    if (size_ == 0) {
      throw std::out_of_range("no shapes");
    }
    remove(size_ - 1);
  }

  void CompositeShape::clear() noexcept
  {
    for (size_t i = 0; i < size_; i++) {
      delete shapes_[i];
    }
    delete[] shapes_;
    shapes_ = nullptr;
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
}
