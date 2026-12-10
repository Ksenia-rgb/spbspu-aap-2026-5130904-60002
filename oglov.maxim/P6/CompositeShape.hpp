#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP
#include <cstddef>
#include "../common/shape.hpp"
namespace oglov
{
  class CompositeShape: public Shape
  {
    size_t capacity_;
    size_t size_;
    Shape** shapes_;
  public:
    CompositeShape():
      capacity_(0),
      size_(0),
      shapes_(nullptr)
    {}
    CompositeShape(size_t capacity);
    CompositeShape(const CompositeShape& oth);
    CompositeShape& operator=(const CompositeShape& oth);
    CompositeShape(CompositeShape&& oth) noexcept;
    CompositeShape& operator=(CompositeShape&& oth) noexcept;

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t& point) override;
    void move(double dx, double dy) override;
    void scale(double k) override;
    Shape* clone() const override;

    void append(const Shape* shape);
    void preappend(const Shape* shape);
    void add(const Shape* shape, size_t pos);
    Shape& last();
    const Shape& last() const;
    Shape& first();
    const Shape& first() const;
    Shape& at(size_t pos);
    const Shape& at(size_t pos) const;
    Shape& get(size_t pos);
    const Shape& get(size_t pos) const;
    void remove(size_t pos);
    void dropFirst() noexcept;
    void dropLast() noexcept;
    void clear() noexcept;
    size_t size() const;
    bool empty() const;
    size_t capacity() const;
    void reserve(int a);
    ~CompositeShape();

    void checkNotEmpty() const;
  };
}
#endif
