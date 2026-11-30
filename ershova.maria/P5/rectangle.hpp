#ifndef RECTANGLE_HPP
#define RECTANGLE_HPP

#include "shape.hpp"

namespace ershova
{
    class Rectangle : public Shape
    {
    public:
        Rectangle(point_t center, double width, double height);

        virtual ~Rectangle() = default;

        double getArea() const override;
        rectangle_t getFrameRect() const override;
        void move(point_t new_pos) override;
        void move(double dx, double dy) override;
        void scale(double factor) override;

    private:
        point_t center_;
        double width_;
        double height_;
    };
}

#endif
