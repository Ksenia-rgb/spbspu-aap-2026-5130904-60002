#include "composite-shape.hpp"
#include <limits>
#include <stdexcept>
#include <utility>
#include <algorithm>

namespace udovichenko
{
  CompositeShape::CompositeShape(const CompositeShape &other)
  {
    if (other.empty())
    {
      return;
    }

    reserve(other.size_);
    try
    {
      for (std::size_t i = 0; i < other.size_; i++)
      {
        shapes_[i] = other.shapes_[i]->clone();
        size_++;
      }
    }
    catch (...)
    {
      reset();
      throw;
    }
  }

  CompositeShape::CompositeShape(CompositeShape &&other) noexcept
  {
    swap(other);
  }

  CompositeShape &CompositeShape::operator=(const CompositeShape &other)
  {
    if (this == &other)
    {
      return *this;
    }

    CompositeShape temp{other};
    swap(temp);

    return *this;
  }

  CompositeShape &CompositeShape::operator=(CompositeShape &&other) noexcept
  {
    if (this == &other)
    {
      return *this;
    }

    reset();
    swap(other);

    return *this;
  }

  CompositeShape::CompositeShape(IShape *shape)
  {
    if (!shape)
    {
      throw std::invalid_argument("Shape cannot be nullptr");
    }
    shapes_ = new IShape *[1]();
    shapes_[0] = shape;
    size_ = 1;
    capacity_ = 1;
  }

  CompositeShape::CompositeShape(std::size_t capacity)
  {
    reserve(capacity);
  }

  CompositeShape::~CompositeShape()
  {
    reset();
  }

  void CompositeShape::add(std::size_t index, IShape *shape)
  {
    checkIndex(index, true);
    if (!shape)
    {
      throw std::invalid_argument("Shape cannot be nullptr");
    }
    insertRange(index, &shape, 1, false);
  }

  void CompositeShape::add(std::size_t index, const CompositeShape &shape)
  {
    checkIndex(index, true);
    insertRange(index, shape.shapes_, shape.size_, true);
  }

  void CompositeShape::add(std::size_t index, CompositeShape &&shape)
  {
    checkIndex(index, true);
    if (this == &shape)
    {
      throw std::invalid_argument("Cannot move-add elements between same CompositeShape objects");
    }
    insertRange(index, shape.shapes_, shape.size_, false);
    shape.size_ = 0;
  }

  CompositeShape CompositeShape::add(std::size_t index, IShape *shape) const
  {
    if (!shape)
    {
      throw std::invalid_argument("Shape cannot be nullptr");
    }
    CompositeShape result{*this};
    result.add(index, shape);
    return result;
  }

  CompositeShape CompositeShape::add(std::size_t index, const CompositeShape &shape) const
  {
    CompositeShape result{*this};
    result.add(index, shape);
    return result;
  }

  CompositeShape CompositeShape::add(std::size_t index, CompositeShape &&shape) const
  {
    CompositeShape result{*this};
    result.add(index, std::move(shape));
    return result;
  }

  void CompositeShape::append(IShape *shape)
  {
    add(size_, shape);
  }

  void CompositeShape::append(const CompositeShape &shape)
  {
    add(size_, shape);
  }

  void CompositeShape::append(CompositeShape &&shape)
  {
    add(size_, std::move(shape));
  }

  CompositeShape CompositeShape::append(IShape *shape) const
  {
    return add(size_, shape);
  }

  CompositeShape CompositeShape::append(const CompositeShape &shape) const
  {
    return add(size_, shape);
  }

  CompositeShape CompositeShape::append(CompositeShape &&shape) const
  {
    return add(size_, std::move(shape));
  }

  void CompositeShape::preappend(IShape *shape)
  {
    add(0, shape);
  }

  void CompositeShape::preappend(const CompositeShape &shape)
  {
    add(0, shape);
  }

  void CompositeShape::preappend(CompositeShape &&shape)
  {
    add(0, std::move(shape));
  }

  CompositeShape CompositeShape::preappend(IShape *shape) const
  {
    return add(0, shape);
  }

  CompositeShape CompositeShape::preappend(const CompositeShape &shape) const
  {
    return add(0, shape);
  }

  CompositeShape CompositeShape::preappend(CompositeShape &&shape) const
  {
    return add(0, std::move(shape));
  }

  std::size_t CompositeShape::mergeAt(std::size_t index, IShape *shape)
  {
    checkIndex(index, true);
    if (!shape)
    {
      throw std::invalid_argument("Shape cannot be nullptr");
    }

    return insertMergeRange(index, &shape, 1, false);
  }

  std::size_t CompositeShape::mergeAt(std::size_t index, const CompositeShape &shape)
  {
    checkIndex(index, true);
    return insertMergeRange(index, shape.shapes_, shape.size_, true);
  }

  std::size_t CompositeShape::mergeAt(std::size_t index, CompositeShape &&shape)
  {
    checkIndex(index, true);
    if (this == &shape)
    {
      throw std::invalid_argument("Cannot move-merge elements between same CompositeShape objects");
    }
    const std::size_t duplications = insertMergeRange(index, shape.shapes_, shape.size_, false);
    shape.size_ = 0;
    return duplications;
  }

  std::pair< CompositeShape, std::size_t > CompositeShape::mergeAt(std::size_t index, IShape *shape) const
  {
    CompositeShape result{*this};
    const std::size_t duplications = result.mergeAt(index, shape);
    return {std::move(result), duplications};
  }

  std::pair< CompositeShape, std::size_t > CompositeShape::mergeAt(std::size_t index, const CompositeShape &shape) const
  {
    CompositeShape result{*this};
    const std::size_t duplications = result.mergeAt(index, shape);
    return {std::move(result), duplications};
  }

  std::pair< CompositeShape, std::size_t > CompositeShape::mergeAt(std::size_t index, CompositeShape &&shape) const
  {
    CompositeShape result{*this};
    const std::size_t duplications = result.mergeAt(index, std::move(shape));
    return {std::move(result), duplications};
  }

  std::size_t CompositeShape::merge(IShape *shape)
  {
    return mergeAt(size_, shape);
  }

  std::size_t CompositeShape::merge(const CompositeShape &shape)
  {
    return mergeAt(size_, shape);
  }

  std::size_t CompositeShape::merge(CompositeShape &&shape)
  {
    return mergeAt(size_, std::move(shape));
  }

  std::pair< CompositeShape, std::size_t > CompositeShape::merge(IShape *shape) const
  {
    return mergeAt(size_, shape);
  }

  std::pair< CompositeShape, std::size_t > CompositeShape::merge(const CompositeShape &shape) const
  {
    return mergeAt(size_, shape);
  }

  std::pair< CompositeShape, std::size_t > CompositeShape::merge(CompositeShape &&shape) const
  {
    return mergeAt(size_, std::move(shape));
  }

  std::size_t CompositeShape::premerge(IShape *shape)
  {
    return mergeAt(0, shape);
  }

  std::size_t CompositeShape::premerge(const CompositeShape &shape)
  {
    return mergeAt(0, shape);
  }

  std::size_t CompositeShape::premerge(CompositeShape &&shape)
  {
    return mergeAt(0, std::move(shape));
  }

  std::pair< CompositeShape, std::size_t > CompositeShape::premerge(IShape *shape) const
  {
    return mergeAt(0, shape);
  }

  std::pair< CompositeShape, std::size_t > CompositeShape::premerge(const CompositeShape &shape) const
  {
    return mergeAt(0, shape);
  }

  std::pair< CompositeShape, std::size_t > CompositeShape::premerge(CompositeShape &&shape) const
  {
    return mergeAt(0, std::move(shape));
  }

  std::size_t CompositeShape::unduplicate()
  {
    std::size_t duplications = 0;
    for (std::size_t i = 0; i < size_; i++)
    {
      for (std::size_t j = i + 1; j < size_;)
      {
        if (shapes_[i] == shapes_[j])
        {
          std::move(shapes_ + j + 1, shapes_ + size_, shapes_ + j);
          size_--;
          duplications++;
        }
        else
        {
          j++;
        }
      }
    }
    return duplications;
  }

  std::pair< CompositeShape, std::size_t > CompositeShape::unduplicate() const
  {
    CompositeShape result{size_};
    const std::size_t duplications = result.premerge(*this);
    return {std::move(result), duplications};
  }

  void CompositeShape::remove(std::size_t index)
  {
    checkIndex(index, false);
    if (size_ == 1)
    {
      clear();
      return;
    }

    const IShape *const shape = shapes_[index];
    std::move(shapes_ + index + 1, shapes_ + size_, shapes_ + index);
    size_--;
    if (countShapes(shape) == 0)
    {
      delete shape;
    }
  }

  void CompositeShape::dropFirst()
  {
    if (empty())
    {
      return;
    }
    remove(0);
  }

  void CompositeShape::dropLast()
  {
    if (empty())
    {
      return;
    }
    remove(size_ - 1);
  }

  void CompositeShape::clear() noexcept
  {
    for (std::size_t i = 0; i < size_; i++)
    {
      bool already_deleted = false;
      for (std::size_t j = 0; j < i; j++)
      {
        if (shapes_[i] == shapes_[j])
        {
          already_deleted = true;
          break;
        }
      }
      if (!already_deleted)
      {
        delete shapes_[i];
      }
    }
    size_ = 0;
  }

  IShape &CompositeShape::get(std::size_t index) noexcept
  {
    return *shapes_[index];
  }

  const IShape &CompositeShape::get(std::size_t index) const noexcept
  {
    return *shapes_[index];
  }

  IShape &CompositeShape::at(std::size_t index)
  {
    checkIndex(index, false);
    return *shapes_[index];
  }

  const IShape &CompositeShape::at(std::size_t index) const
  {
    checkIndex(index, false);
    return *shapes_[index];
  }

  IShape &CompositeShape::last()
  {
    return at(size_ - 1);
  }

  const IShape &CompositeShape::last() const
  {
    return at(size_ - 1);
  }

  IShape &CompositeShape::first()
  {
    return at(0);
  }

  const IShape &CompositeShape::first() const
  {
    return at(0);
  }

  std::size_t CompositeShape::size() const noexcept
  {
    return size_;
  }

  bool CompositeShape::empty() const noexcept
  {
    return size_ == 0;
  }

  std::size_t CompositeShape::countShapes(const IShape *shape) const noexcept
  {
    if (empty())
    {
      return 0;
    }
    return std::count(shapes_, shapes_ + size_, shape);
  }

  void CompositeShape::reserve(std::size_t capacity)
  {
    if (capacity_ >= capacity)
    {
      return;
    }

    const auto temp = new IShape *[capacity]();
    if (shapes_)
    {
      std::copy(shapes_, shapes_ + size_, temp);
      delete[] shapes_;
    }
    capacity_ = capacity;
    shapes_ = temp;
  }

  void CompositeShape::shrink()
  {
    if (capacity_ == size_)
    {
      return;
    }
    if (empty())
    {
      capacity_ = 0;
      delete[] shapes_;
      shapes_ = nullptr;
      return;
    }

    const auto temp = new IShape *[size_];
    if (shapes_)
    {
      std::copy(shapes_, shapes_ + size_, temp);
      delete[] shapes_;
    }
    shapes_ = temp;
    capacity_ = size_;
  }

  std::size_t CompositeShape::capacity() const noexcept
  {
    return capacity_;
  }

  std::size_t CompositeShape::calculateNewCapacity(std::size_t required_size) const noexcept
  {
    if (capacity_ == 0)
    {
      return required_size;
    }
    static constexpr std::size_t SMALL_CAPACITY = 4096;
    std::size_t new_capacity = capacity_;
    while (required_size > new_capacity)
    {
      std::size_t addition_capacity = new_capacity;
      if (new_capacity > SMALL_CAPACITY)
      {
        addition_capacity /= 2;
      }
      new_capacity += addition_capacity;
    }
    return new_capacity;
  }

  void CompositeShape::reset() noexcept
  {
    clear();
    delete[] shapes_;
    shapes_ = nullptr;
    capacity_ = 0;
  }

  void CompositeShape::swap(CompositeShape &other) noexcept
  {
    std::swap(size_, other.size_);
    std::swap(capacity_, other.capacity_);
    std::swap(shapes_, other.shapes_);
  }

  void CompositeShape::checkIndex(std::size_t index, bool include_end) const
  {
    if (index > size_ || (!include_end && index == size_))
    {
      throw std::out_of_range("Index out of range");
    }
  }

  void CompositeShape::insertRange(std::size_t index, IShape **shapes, std::size_t count, bool clone)
  {
    if (count == 0)
    {
      return;
    }
    const bool is_self = shapes_ == shapes;
    if (!clone && is_self)
    {
      return;
    }
    reserve(calculateNewCapacity(size_ + count));
    std::move_backward(shapes_ + index, shapes_ + size_, shapes_ + size_ + count);
    if (clone)
    {
      std::size_t cloned = 0;
      try
      {
        for (; cloned < count; cloned++)
        {
          const auto &src = is_self ? shapes_[cloned >= index ? cloned + count : cloned] : shapes[cloned];
          shapes_[index + cloned] = src->clone();
        }
      }
      catch (...)
      {
        for (std::size_t i = 0; i < cloned; i++)
        {
          delete shapes_[index + i];
        }
        std::move(shapes_ + index + count, shapes_ + size_ + count, shapes_ + index);
        throw;
      }
    }
    else
    {
      std::move(shapes, shapes + count, shapes_ + index);
    }
    size_ += count;
  }

  std::size_t CompositeShape::insertMergeRange(std::size_t index, IShape **shapes, std::size_t count, bool clone)
  {
    if (count == 0)
    {
      return 0;
    }
    const auto additions = new IShape *[count];
    std::size_t additions_size = 0;
    for (std::size_t i = 0; i < count; i++)
    {
      bool duplicate = countShapes(shapes[i]) != 0;
      for (std::size_t j = 0; !duplicate && j < additions_size; j++)
      {
        duplicate = shapes[i] == additions[j];
      }
      if (!duplicate)
      {
        additions[additions_size++] = shapes[i];
      }
    }

    try
    {
      insertRange(index, additions, additions_size, clone);
    }
    catch (...)
    {
      delete[] additions;
      throw;
    }

    delete[] additions;
    return count - additions_size;
  }
}
