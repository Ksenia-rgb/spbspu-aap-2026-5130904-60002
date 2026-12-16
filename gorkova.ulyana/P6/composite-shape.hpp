#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP

#include <cstddef>
#include "../common/shape.hpp"

namespace gorkova
{
  class CompositeShape
  {
  public:
    CompositeShape() noexcept = default;

    CompositeShape(const CompositeShape& other);
    CompositeShape(CompositeShape&& other) noexcept;

    ~CompositeShape();

    CompositeShape& operator=(const CompositeShape& other);
    CompositeShape& operator=(CompositeShape&& other) noexcept;

    void preappend(Shape* shape);
    void append(Shape* shape);
    void add(Shape* shape, std::size_t index);

    Shape& last();
    const Shape& last() const;
    Shape& first();
    const Shape& first() const;

    Shape& at(std::size_t index);
    const Shape& at(std::size_t index) const;
    Shape& get(std::size_t index) noexcept;
    const Shape& get(std::size_t index) const noexcept;

    void remove(std::size_t index);
    void dropFirst();
    void dropLast();
    void clear() noexcept;

    std::size_t size() const noexcept;
    bool empty() const noexcept;
    void reserve(std::size_t new_capacity);
    void shrink();
    std::size_t capacity() const noexcept;

  private:
    Shape** shapes_ = nullptr;
    std::size_t size_ = 0;
    size_t capacity_ = 0;
  };
}

#endif
