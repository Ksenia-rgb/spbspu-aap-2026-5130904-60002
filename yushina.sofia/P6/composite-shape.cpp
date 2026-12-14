#include "composite-shape.hpp"

#include <stdexcept>

yushina::CompositeShape::CompositeShape():
  shapes_(nullptr),
  size_(0),
  capacity_(0)
{}

yushina::CompositeShape::CompositeShape(const CompositeShape &other):
  shapes_(nullptr),
  size_(0),
  capacity_(0)
{
  ensureCapacity(other.size_);

  try
  {
    for (std::size_t i = 0; i < other.size_; ++i)
    {
      shapes_[i] = other.shapes_[i]->clone();
      ++size_;
    }
  }
  catch (...)
  {
    clear();
    throw;
  }
}

yushina::CompositeShape::CompositeShape(CompositeShape &&other) noexcept:
  shapes_(other.shapes_),
  size_(other.size_),
  capacity_(other.capacity_)
{
  other.shapes_ = nullptr;
  other.size_ = 0;
  other.capacity_ = 0;
}

yushina::CompositeShape::~CompositeShape()
{
  clear();
  delete[] shapes_;
}

yushina::CompositeShape &yushina::CompositeShape::operator=(const CompositeShape &other)
{
  if (this != &other)
  {
    CompositeShape temp(other);
    swap(temp);
  }
  return *this;
}

yushina::CompositeShape &yushina::CompositeShape::operator=(CompositeShape &&other) noexcept
{
  if (this != &other)
  {
    clear();
    delete[] shapes_;

    shapes_ = other.shapes_;
    size_ = other.size_;
    capacity_ = other.capacity_;

    other.shapes_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
  }
  return *this;
}

void yushina::CompositeShape::append(const Shape &shape)
{
  add(size_, shape);
}

void yushina::CompositeShape::prepend(const Shape &shape)
{
  add(0, shape);
}

void yushina::CompositeShape::add(std::size_t index, const Shape &shape)
{
  if (index > size_)
  {
    throw std::out_of_range("Index is out of range");
  }

  Shape *newShape = shape.clone();

  try
  {
    ensureCapacity(size_ + 1);
  }
  catch (...)
  {
    delete newShape;
    throw;
  }

  for (std::size_t i = size_; i > index; --i)
  {
    shapes_[i] = shapes_[i - 1];
  }

  shapes_[index] = newShape;
  ++size_;
}

yushina::Shape &yushina::CompositeShape::first()
{
  if (empty())
  {
    throw std::logic_error("CompositeShape is empty");
  }
  return *shapes_[0];
}

const yushina::Shape &yushina::CompositeShape::first() const
{
  if (empty())
  {
    throw std::logic_error("CompositeShape is empty");
  }
  return *shapes_[0];
}

yushina::Shape &yushina::CompositeShape::last()
{
  if (empty())
  {
    throw std::logic_error("CompositeShape is empty");
  }
  return *shapes_[size_ - 1];
}

const yushina::Shape &yushina::CompositeShape::last() const
{
  if (empty())
  {
    throw std::logic_error("CompositeShape is empty");
  }
  return *shapes_[size_ - 1];
}

yushina::Shape &yushina::CompositeShape::at(std::size_t index)
{
  if (index >= size_)
  {
    throw std::out_of_range("Index is out of range");
  }
  return *shapes_[index];
}

const yushina::Shape &yushina::CompositeShape::at(std::size_t index) const
{
  if (index >= size_)
  {
    throw std::out_of_range("Index is out of range");
  }
  return *shapes_[index];
}

yushina::Shape &yushina::CompositeShape::get(std::size_t index)
{
  return at(index);
}

const yushina::Shape &yushina::CompositeShape::get(std::size_t index) const
{
  return at(index);
}

void yushina::CompositeShape::remove(std::size_t index)
{
  if (index >= size_)
  {
    throw std::out_of_range("Index is out of range");
  }

  delete shapes_[index];

  for (std::size_t i = index; i + 1 < size_; ++i)
  {
    shapes_[i] = shapes_[i + 1];
  }

  --size_;
}

void yushina::CompositeShape::dropFirst()
{
  if (empty())
  {
    throw std::logic_error("CompositeShape is empty");
  }
  remove(0);
}

void yushina::CompositeShape::dropLast()
{
  if (empty())
  {
    throw std::logic_error("CompositeShape is empty");
  }
  remove(size_ - 1);
}

void yushina::CompositeShape::clear() noexcept
{
  for (std::size_t i = 0; i < size_; ++i)
  {
    delete shapes_[i];
  }

  size_ = 0;
}

std::size_t yushina::CompositeShape::size() const noexcept
{
  return size_;
}

bool yushina::CompositeShape::empty() const noexcept
{
  return size_ == 0;
}

double yushina::CompositeShape::getArea() const
{
  double area = 0.0;

  for (std::size_t i = 0; i < size_; ++i)
  {
    area += shapes_[i]->getArea();
  }

  return area;
}

yushina::rectangle_t yushina::CompositeShape::getFrameRect() const
{
  if (empty())
  {
    throw std::logic_error("CompositeShape is empty");
  }

  rectangle_t firstFrame = shapes_[0]->getFrameRect();

  double left = firstFrame.pos.x - firstFrame.width / 2.0;
  double right = firstFrame.pos.x + firstFrame.width / 2.0;
  double top = firstFrame.pos.y + firstFrame.height / 2.0;
  double bottom = firstFrame.pos.y - firstFrame.height / 2.0;

  for (std::size_t i = 1; i < size_; ++i)
  {
    rectangle_t frame = shapes_[i]->getFrameRect();

    double currentLeft = frame.pos.x - frame.width / 2.0;
    double currentRight = frame.pos.x + frame.width / 2.0;
    double currentTop = frame.pos.y + frame.height / 2.0;
    double currentBottom = frame.pos.y - frame.height / 2.0;

    if (currentLeft < left)
    {
      left = currentLeft;
    }
    if (currentRight > right)
    {
      right = currentRight;
    }
    if (currentTop > top)
    {
      top = currentTop;
    }
    if (currentBottom < bottom)
    {
      bottom = currentBottom;
    }
  }

  rectangle_t result;
  result.width = right - left;
  result.height = top - bottom;
  result.pos.x = left + result.width / 2.0;
  result.pos.y = bottom + result.height / 2.0;

  return result;
}

void yushina::CompositeShape::move(const point_t &new_pos)
{
  rectangle_t frame = getFrameRect();

  move(new_pos.x - frame.pos.x, new_pos.y - frame.pos.y);
}

void yushina::CompositeShape::move(double dx, double dy)
{
  for (std::size_t i = 0; i < size_; ++i)
  {
    shapes_[i]->move(dx, dy);
  }
}

void yushina::CompositeShape::scale(double k)
{
  if (k <= 0.0)
  {
    throw std::invalid_argument("Scale factor must be positive");
  }

  rectangle_t frame = getFrameRect();

  for (std::size_t i = 0; i < size_; ++i)
  {
    point_t oldPos = shapes_[i]->getFrameRect().pos;

    point_t newPos;
    newPos.x = frame.pos.x + (oldPos.x - frame.pos.x) * k;
    newPos.y = frame.pos.y + (oldPos.y - frame.pos.y) * k;

    shapes_[i]->move(newPos);
    shapes_[i]->scale(k);
  }
}

yushina::Shape *yushina::CompositeShape::clone() const
{
  return new CompositeShape(*this);
}

void yushina::CompositeShape::ensureCapacity(std::size_t required)
{
  if (required <= capacity_)
  {
    return;
  }

  std::size_t newCapacity = capacity_ == 0 ? 1 : capacity_ * 2;

  while (newCapacity < required)
  {
    newCapacity *= 2;
  }

  Shape **newShapes = new Shape *[newCapacity];

  for (std::size_t i = 0; i < size_; ++i)
  {
    newShapes[i] = shapes_[i];
  }

  delete[] shapes_;

  shapes_ = newShapes;
  capacity_ = newCapacity;
}

void yushina::CompositeShape::swap(CompositeShape &other) noexcept
{
  Shape **tempShapes = shapes_;
  shapes_ = other.shapes_;
  other.shapes_ = tempShapes;

  std::size_t tempSize = size_;
  size_ = other.size_;
  other.size_ = tempSize;

  std::size_t tempCapacity = capacity_;
  capacity_ = other.capacity_;
  other.capacity_ = tempCapacity;
}
