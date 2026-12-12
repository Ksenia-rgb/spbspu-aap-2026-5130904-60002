#ifndef COMPOSITE_HPP
#define COMPOSITE_HPP
#include <cstddef>
#include <shape.hpp>

namespace bykov
{
  class Composite
  {
  public:
    Composite() noexcept;
    Composite(const Composite& other);
    Composite(Composite&& other) noexcept;
    Composite& operator=(const Composite& other);
    Composite& operator=(Composite&& other) noexcept;
    virtual ~Composite();

    void add(std::size_t index, Shape* shape);
    void append(Shape* shape);
    void preappend(Shape* shape);
    Shape& at(std::size_t index);
    const Shape& at(std::size_t index) const;
    Shape& get(std::size_t index) noexcept;
    const Shape& get(std::size_t index) const noexcept;
    Shape& first();
    const Shape& first() const;
    Shape& last();
    const Shape& last() const;
    bool remove(std::size_t index) noexcept;
    bool dropFirst();
    bool dropLast();
    void clear() noexcept;
    std::size_t size() const noexcept;
    bool empty() const noexcept;
    Shape* const* data() noexcept;
    const Shape* const* data() const noexcept;

  private:
    Shape** data_;
    std::size_t size_;
    void swap(Composite& other) noexcept;
  };
}

#endif
