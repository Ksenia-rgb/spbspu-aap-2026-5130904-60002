#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP

#include <cstddef>

#include "../common/shape.hpp"

namespace korotkin
{
  class CompositeShape
  {
  public:
    CompositeShape();
    CompositeShape(const CompositeShape &other);
    CompositeShape(CompositeShape &&other) noexcept;
    ~CompositeShape();

    CompositeShape &operator=(const CompositeShape &other);
    CompositeShape &operator=(CompositeShape &&other) noexcept;

    void preappend(const Shape &shape);
    void append(const Shape &shape);
    void add(const Shape &shape, std::size_t index);

    Shape &first();
    const Shape &first() const;
    Shape &last();
    const Shape &last() const;

    Shape &at(std::size_t index);
    const Shape &at(std::size_t index) const;
    Shape &get(std::size_t index);
    const Shape &get(std::size_t index) const;

    void remove(std::size_t index);
    void dropFirst();
    void dropLast();
    void clear();

    std::size_t size() const;

    bool empty() const;

  private:
    std::size_t size_;
    Shape **shapes_;
  };
}

#endif
