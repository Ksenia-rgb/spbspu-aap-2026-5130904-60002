#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP
#include <cstddef>
#include <utility>
#include "../common/shape.hpp"

namespace udovichenko
{
  class CompositeShape
  {
  public:
    CompositeShape() noexcept = default;
    CompositeShape(const CompositeShape &other);
    CompositeShape(CompositeShape &&other) noexcept;
    CompositeShape &operator=(const CompositeShape &other);
    CompositeShape &operator=(CompositeShape &&other) noexcept;
    CompositeShape(std::size_t capacity);
    CompositeShape(IShape *shape);
    virtual ~CompositeShape();

    void add(std::size_t index, IShape *shape);
    void add(std::size_t index, const CompositeShape &shape);
    void add(std::size_t index, CompositeShape &&shape);
    CompositeShape add(std::size_t index, IShape *shape) const;
    CompositeShape add(std::size_t index, const CompositeShape &shape) const;
    CompositeShape add(std::size_t index, CompositeShape &&shape) const;
    void append(IShape *shape);
    void append(const CompositeShape &shape);
    void append(CompositeShape &&shape);
    CompositeShape append(IShape *shape) const;
    CompositeShape append(const CompositeShape &shape) const;
    CompositeShape append(CompositeShape &&shape) const;
    void preappend(IShape *shape);
    void preappend(const CompositeShape &shape);
    void preappend(CompositeShape &&shape);
    CompositeShape preappend(IShape *shape) const;
    CompositeShape preappend(const CompositeShape &shape) const;
    CompositeShape preappend(CompositeShape &&shape) const;
    std::size_t mergeAt(std::size_t index, IShape *shape);
    std::size_t mergeAt(std::size_t index, const CompositeShape &shape);
    std::size_t mergeAt(std::size_t index, CompositeShape &&shape);
    std::pair< CompositeShape, std::size_t > mergeAt(std::size_t index, IShape *shape) const;
    std::pair< CompositeShape, std::size_t > mergeAt(std::size_t index, const CompositeShape &shape) const;
    std::pair< CompositeShape, std::size_t > mergeAt(std::size_t index, CompositeShape &&shape) const;
    std::size_t merge(IShape *shape);
    std::size_t merge(const CompositeShape &shape);
    std::size_t merge(CompositeShape &&shape);
    std::pair< CompositeShape, std::size_t > merge(IShape *shape) const;
    std::pair< CompositeShape, std::size_t > merge(const CompositeShape &shape) const;
    std::pair< CompositeShape, std::size_t > merge(CompositeShape &&shape) const;
    std::size_t premerge(IShape *shape);
    std::size_t premerge(const CompositeShape &shape);
    std::size_t premerge(CompositeShape &&shape);
    std::pair< CompositeShape, std::size_t > premerge(IShape *shape) const;
    std::pair< CompositeShape, std::size_t > premerge(const CompositeShape &shape) const;
    std::pair< CompositeShape, std::size_t > premerge(CompositeShape &&shape) const;

    std::size_t unduplicate();
    std::pair< CompositeShape, std::size_t > unduplicate() const;
    void remove(std::size_t index);
    void dropFirst();
    void dropLast();
    void clear() noexcept;

    IShape &get(std::size_t index) noexcept;
    const IShape &get(std::size_t index) const noexcept;
    IShape &at(std::size_t index);
    const IShape &at(std::size_t index) const;
    IShape &last();
    const IShape &last() const;
    IShape &first();
    const IShape &first() const;
    std::size_t size() const noexcept;
    bool empty() const noexcept;
    std::size_t countShapes(const IShape *shape) const noexcept;

    void reserve(std::size_t capacity);
    void shrink();
    std::size_t capacity() const noexcept;

  private:
    std::size_t size_ = 0;
    std::size_t capacity_ = 0;
    IShape **shapes_ = nullptr;

    std::size_t calculateNewCapacity(std::size_t required_size) const noexcept;
    void reset() noexcept;
    void swap(CompositeShape &other) noexcept;

    void checkIndex(std::size_t index, bool include_end) const;
    void insertRange(std::size_t index, IShape **shapes, std::size_t count, bool clone);
    std::size_t insertMergeRange(std::size_t index, IShape **shapes, std::size_t count, bool clone);
  };
}

#endif
