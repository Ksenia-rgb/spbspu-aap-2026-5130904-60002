#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP

#include <stdexcept>
#include "../common/shape.hpp"

namespace lukonin
{

  class CompositeShape
  {
    Shape** shps_ = nullptr;
    size_t size_ = 0;
    size_t capacity_ = 0;

  public:
    CompositeShape() noexcept = default;
    CompositeShape(const CompositeShape& other);
    CompositeShape(CompositeShape&& other) noexcept;

    ~CompositeShape();

    CompositeShape& operator=(const CompositeShape& other);
    CompositeShape& operator=(CompositeShape&& other) noexcept;

    void preappend(Shape* shape);
    void append(Shape* shape);

    void add(Shape* shape, size_t index);

    Shape& last();
    const Shape& last() const;
    Shape& first();
    const Shape& first() const;

    Shape& at(size_t index);
    const Shape& at(size_t index) const;
    Shape& get(size_t index) noexcept;
    const Shape& get(size_t index) const noexcept;

    void remove(size_t index);

    void dropLast();
    void dropFirst();

    void clear() noexcept;
    size_t size() const noexcept;
    bool empty() const noexcept;

    void reserve(size_t new_size);
    void shrink();
    size_t capacity() const noexcept;
  };
}

#endif
