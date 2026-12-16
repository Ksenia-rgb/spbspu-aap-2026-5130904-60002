#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP

#include "../common/shape.hpp"
#include <cstddef>

namespace ershova
{
    class CompositeShape
    {
    public:
        CompositeShape();
        CompositeShape(const CompositeShape& other);
        CompositeShape(CompositeShape&& other) noexcept;

        ~CompositeShape();

        CompositeShape& operator=(const CompositeShape& other);
        CompositeShape& operator=(CompositeShape&& other) noexcept;

        void preappend(Shape* shape);
        void append(Shape* shape);
        void add(std::size_t index, Shape* shape);

        Shape& first();
        const Shape& first() const;

        Shape& last();
        const Shape& last() const;

        Shape& at(std::size_t index);
        const Shape& at(std::size_t index) const;

        Shape& get(std::size_t index);
        const Shape& get(std::size_t index) const;

        void remove(std::size_t index);
        void dropFirst();
        void dropLast();

        void clear();

        void reserve(std::size_t new_capacity);
        void shrink();

        std::size_t size() const;
        std::size_t capacity() const;

        bool empty() const;

    private:
        Shape** shapes_;
        std::size_t size_;
        std::size_t capacity_;
    };
}

#endif