#include "composite.hpp"
#include <cassert>
#include <cstddef>
#include <shape.hpp>
#include <limits>
#include <stdexcept>
#include <utility>

namespace bykov
{
  static bool containsComposite(const Composite& parent, const Composite& target)
  {
    if (&parent == &target)
    {
      return true;
    }
    for (std::size_t i = 0; i < parent.size(); ++i)
    {
      const Composite* const child = dynamic_cast< const Composite* >(&parent.get(i));
      if (child && containsComposite(*child, target))
      {
        return true;
      }
    }
    return false;
  }

  static bool ownsDescendant(const Composite& parent, const Shape* shape)
  {
    for (std::size_t i = 0; i < parent.size(); ++i)
    {
      const Composite* const child = dynamic_cast< const Composite* >(&parent.get(i));
      if (&parent.get(i) == shape || (child && ownsDescendant(*child, shape)))
      {
        return true;
      }
    }
    return false;
  }
}

bykov::Composite::Composite() noexcept:
  data_(nullptr),
  size_(0)
{}

bykov::Composite::Composite(const Composite& other):
  Composite()
{
  data_ = new Shape*[other.size_];
  while (size_ < other.size_)
  {
    data_[size_] = other.get(size_).clone();
    ++size_;
  }
}

bykov::Composite::Composite(Composite&& other) noexcept:
  Composite()
{
  swap(other);
}

bykov::Composite& bykov::Composite::operator=(const Composite& other)
{
  if (this != &other)
  {
    Composite copy(other);
    swap(copy);
  }
  return *this;
}

bykov::Composite& bykov::Composite::operator=(Composite&& other) noexcept
{
  if (!containsComposite(other, *this))
  {
    Composite moved(std::move(other));
    swap(moved);
  }
  return *this;
}

bykov::Composite::~Composite()
{
  clear();
}

void bykov::Composite::swap(Composite& other) noexcept
{
  std::swap(data_, other.data_);
  std::swap(size_, other.size_);
}

void bykov::Composite::add(std::size_t index, Shape* shape)
{
  if (index > size_)
  {
    throw std::out_of_range("Invalid insertion index");
  }
  const Composite* const group = dynamic_cast< const Composite* >(shape);
  if (!shape || ownsDescendant(*this, shape) || (group && containsComposite(*group, *this)))
  {
    throw std::invalid_argument("Cannot take ownership of this shape");
  }
  if (size_ == std::numeric_limits< std::size_t >::max())
  {
    throw std::overflow_error("Too many shapes");
  }
  Shape** const items = new Shape*[size_ + 1];
  for (std::size_t i = 0; i < index; ++i)
  {
    items[i] = data_[i];
  }
  items[index] = shape;
  for (std::size_t i = index; i < size_; ++i)
  {
    items[i + 1] = data_[i];
  }
  delete[] data_;
  data_ = items;
  ++size_;
}

void bykov::Composite::append(Shape* shape)
{
  add(size_, shape);
}

void bykov::Composite::preappend(Shape* shape)
{
  add(0, shape);
}

bool bykov::Composite::remove(std::size_t index) noexcept
{
  if (index >= size_)
  {
    return false;
  }
  Shape* const removed = data_[index];
  for (std::size_t i = index + 1; i < size_; ++i)
  {
    data_[i - 1] = data_[i];
  }
  --size_;
  data_[size_] = nullptr;
  delete removed;
  return true;
}

void bykov::Composite::clear() noexcept
{
  for (std::size_t i = 0; i < size_; ++i)
  {
    delete data_[i];
  }
  size_ = 0;
  delete[] data_;
  data_ = nullptr;
}

bool bykov::Composite::dropFirst()
{
  if (empty())
  {
    throw std::out_of_range("Cannot drop from an empty composite");
  }
  return remove(0);
}

bool bykov::Composite::dropLast()
{
  if (empty())
  {
    throw std::out_of_range("Cannot drop from an empty composite");
  }
  return remove(size_ - 1);
}

bykov::Shape& bykov::Composite::get(std::size_t index) noexcept
{
  assert(index < size_);
  return *data_[index];
}

bykov::Shape& bykov::Composite::at(std::size_t index)
{
  if (index >= size_)
  {
    throw std::out_of_range("Invalid shape index");
  }
  return get(index);
}

bykov::Shape& bykov::Composite::first()
{
  return at(0);
}

bykov::Shape& bykov::Composite::last()
{
  return at(empty() ? 0 : size_ - 1);
}

const bykov::Shape& bykov::Composite::get(std::size_t index) const noexcept
{
  assert(index < size_);
  return *data_[index];
}

const bykov::Shape& bykov::Composite::at(std::size_t index) const
{
  if (index >= size_)
  {
    throw std::out_of_range("Invalid shape index");
  }
  return get(index);
}

const bykov::Shape& bykov::Composite::first() const
{
  return at(0);
}

const bykov::Shape& bykov::Composite::last() const
{
  return at(empty() ? 0 : size_ - 1);
}

std::size_t bykov::Composite::size() const noexcept
{
  return size_;
}

bool bykov::Composite::empty() const noexcept
{
  return size_ == 0;
}

bykov::Shape* const* bykov::Composite::data() noexcept
{
  return data_;
}

const bykov::Shape* const* bykov::Composite::data() const noexcept
{
  return data_;
}
