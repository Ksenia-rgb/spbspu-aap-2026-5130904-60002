#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP
#include "../common/shape.hpp"

#include <stdexcept>

namespace kazbanov
{
  class CompositeShape
  {
  public:
    CompositeShape();
    CompositeShape(const CompositeShape& other);
    CompositeShape(CompositeShape&& other) noexcept;
    CompositeShape& operator=(const CompositeShape& other);
    CompositeShape& operator=(CompositeShape&& other) noexcept;
    ~CompositeShape();

    void preappend(Shape* shape);
    void append(Shape* shape);

    void add(size_t index, Shape* shape);
    void remove(size_t index);

    void dropFirst();
    void dropLast();

    void clear() noexcept;
    size_t size() const noexcept;
    bool empty() const noexcept;

    void reserve(size_t size);
    void shrink();
    size_t capacity() const noexcept;

    Shape& first();
    const Shape& first() const;
    Shape& last();
    const Shape& last() const;
    Shape& at(size_t index);
    const Shape& at(size_t index) const;
    Shape& get(size_t index) noexcept;
    const Shape& get(size_t index) const noexcept;

  private:
    void swap(CompositeShape& shape) noexcept;

    Shape** shapes_;
    size_t size_;
    size_t capacity_;
  };
}

#endif
