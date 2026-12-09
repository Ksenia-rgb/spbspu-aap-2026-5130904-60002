#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP

#include <cstddef>

#include "../common/base-types.hpp"
#include "../common/shape.hpp"

namespace fedorov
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

    void preappend(const Shape& shape);
    void append(const Shape& shape);
    void add(const Shape& shape, std::size_t pos);

    Shape& first();
    const Shape& first() const;
    Shape& last();
    const Shape& last() const;

    Shape& at(std::size_t pos);
    const Shape& at(std::size_t pos) const;
    Shape& get(std::size_t pos) noexcept;
    const Shape& get(std::size_t pos) const noexcept;

    void remove(std::size_t pos);
    void dropFirst();
    void dropLast();
    void clear() noexcept;
    std::size_t size() const noexcept;
    bool empty() const noexcept;
  private:
    std::size_t size_;
    Shape** shapes_;
  };
}

#endif
