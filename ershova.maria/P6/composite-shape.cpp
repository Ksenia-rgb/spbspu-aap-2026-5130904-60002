#include "composite-shape.hpp"
#include <stdexcept>

namespace ershova
{
    CompositeShape::CompositeShape() :
        shapes_(nullptr),
        size_(0),
        capacity_(0)
    {
    }
    CompositeShape::CompositeShape(const CompositeShape& other) :
        shapes_(new Shape*[other.capacity_]),
        size_(other.size_),
        capacity_(other.capacity_)
    {
        std::size_t count = 0;
        try
        {
            for (std::size_t i = 0; i < size_; ++i)
            {
                shapes_[i] = other.shapes_[i]->clone();
                ++count;
            }
        }
        catch (...)
        {
            for (std::size_t i = 0; i < count; ++i)
            {
                delete shapes_[i];
            }
            delete[] shapes_;
            throw;
        }
    }
    CompositeShape::CompositeShape(CompositeShape&& other) noexcept :
        shapes_(other.shapes_),
        size_(other.size_),
        capacity_(other.capacity_)
    {
        other.shapes_ = nullptr;
        other.size_ = 0;
        other.capacity_ = 0;
    }
    CompositeShape::~CompositeShape()
    {
        clear();
        delete[] shapes_;
    }
    CompositeShape& CompositeShape::operator=(const CompositeShape& other)
    {
        if (this != &other)
        {
            CompositeShape copy(other);

            Shape** old_shapes = shapes_;
            std::size_t old_size = size_;
            std::size_t old_capacity = capacity_;

            shapes_ = copy.shapes_;
            size_ = copy.size_;
            capacity_ = copy.capacity_;

            copy.shapes_ = old_shapes;
            copy.size_ = old_size;
            copy.capacity_ = old_capacity;
        }

        return *this;
    }
    CompositeShape& CompositeShape::operator=(CompositeShape&& other) noexcept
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
    void CompositeShape::reserve(std::size_t new_capacity)
    {
        if (new_capacity <= capacity_)
        {
            return;
        }

        Shape** new_shapes = new Shape * [new_capacity];

        for (std::size_t i = 0; i < size_; ++i)
        {
            new_shapes[i] = shapes_[i];
        }

        delete[] shapes_;

        shapes_ = new_shapes;
        capacity_ = new_capacity;
    }
    void CompositeShape::shrink()
    {
        if (size_ == capacity_)
        {
            return;
        }

        if (size_ == 0)
        {
            delete[] shapes_;
            shapes_ = nullptr;
            capacity_ = 0;
            return;
        }

        Shape** new_shapes = new Shape * [size_];

        for (std::size_t i = 0; i < size_; ++i)
        {
            new_shapes[i] = shapes_[i];
        }

        delete[] shapes_;

        shapes_ = new_shapes;
        capacity_ = size_;
    }
    void CompositeShape::append(Shape* shape)
    {
        add(size_, shape);
    }
    void CompositeShape::preappend(Shape* shape)
    {
        add(0, shape);
    }
    void CompositeShape::add(std::size_t index, Shape* shape)
    {
        if (shape == nullptr)
        {
            throw std::invalid_argument("Error: Cannot add a null shape");
        }

        if (index > size_)
        {
            throw std::out_of_range("Error: Invalid index");
        }

        if (size_ == capacity_)
        {
            std::size_t new_capacity;
            
            if (capacity_ == 0)
            {
                new_capacity = 1;
            }
            else
            {
                new_capacity = capacity_ * 2;
            }

            reserve(new_capacity);
        }

        for (std::size_t i = size_; i > index; --i)
        {
            shapes_[i] = shapes_[i - 1];
        }

        shapes_[index] = shape;
        ++size_;
    }
    Shape& CompositeShape::first()
    {
        return at(0);
    }

    const Shape& CompositeShape::first() const
    {
        return at(0);
    }
    Shape& CompositeShape::last()
    {
        if (empty())
        {
            throw std::out_of_range("Error: CompositeShape is empty");
        }

        return *shapes_[size_ - 1];
    }

    const Shape& CompositeShape::last() const
    {
        if (empty())
        {
            throw std::out_of_range("Error: CompositeShape is empty");
        }

        return *shapes_[size_ - 1];
    }
    Shape& CompositeShape::at(std::size_t index)
    {
        if (index >= size_)
        {
            throw std::out_of_range("Error: Invalid index");
        }

        return *shapes_[index];
    }

    const Shape& CompositeShape::at(std::size_t index) const
    {
        if (index >= size_)
        {
            throw std::out_of_range("Error: Invalid index");
        }

        return *shapes_[index];
    }
    Shape& CompositeShape::get(std::size_t index)
    {
        return *shapes_[index];
    }

    const Shape& CompositeShape::get(std::size_t index) const
    {
        return *shapes_[index];
    }
    void CompositeShape::remove(std::size_t index)
    {
        if (index >= size_)
        {
            throw std::out_of_range("Error: Invalid index");
        }

        delete shapes_[index];

        for (std::size_t i = index; i + 1 < size_; ++i)
        {
            shapes_[i] = shapes_[i + 1];
        }

        --size_;
    }
    void CompositeShape::dropFirst()
    {
        remove(0);
    }
    void CompositeShape::dropLast()
    {
        if (empty())
        {
            throw std::out_of_range("Error: CompositeShape is empty");
        }

        remove(size_ - 1);
    }
    void CompositeShape::clear()
    {
        for (std::size_t i = 0; i < size_; ++i)
        {
            delete shapes_[i];
        }

        size_ = 0;
    }
    std::size_t CompositeShape::size() const
    {
        return size_;
    }
    std::size_t CompositeShape::capacity() const
    {
        return capacity_;
    }
    bool CompositeShape::empty() const
    {
        return size_ == 0;
    }
}