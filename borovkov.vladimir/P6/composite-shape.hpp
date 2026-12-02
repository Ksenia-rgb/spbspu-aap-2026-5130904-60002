#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP

#include <cstddef>
#include "../common/base-types.hpp"
#include "../common/shape.hpp"

namespace borovkov
{
  class CompositeShape: public Shape
  {
  public:
    CompositeShape();
    CompositeShape(const CompositeShape& other);
    CompositeShape(CompositeShape&& other) noexcept;
    CompositeShape& operator=(const CompositeShape& other);
    CompositeShape& operator=(CompositeShape&& other) noexcept;
    ~CompositeShape() override;

    Shape* clone() const override;
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t& new_pos) override;
    void move(double x, double y) override;
    void scale(double factor) override;

    void scale(double factor, const point_t& scale_center);

    void preappend(Shape* shape);
    void append(Shape* shape);
    void add(Shape* shape, size_t pos);

    const Shape& last() const;
    const Shape& first() const;
    const Shape& at(size_t pos) const;
    const Shape& get(size_t pos) const;

    void remove(size_t pos);
    void dropFirst();
    void dropLast();

    void clear() noexcept;
    size_t size() const noexcept;
    bool empty() const noexcept;

  private:
    Shape** data_;
    size_t len_;
  };
}

#endif
