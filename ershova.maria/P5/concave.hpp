#ifndef CONCAVE_HPP
#define CONCAVE_HPP
#include <cstddef>
#include "shape.hpp"

namespace ershova
{
    const std::size_t NUM = 4;

    class Concave : public Shape
    {
    public:
        Concave(point_t a, point_t b, point_t c, point_t d);

        double getArea() const override;
        rectangle_t getFrameRect() const override;
        void move(point_t pos) override;
        void move(double dx, double dy) override;
        void scale(double factor) override;

        point_t getCenter() const;

    private:
        point_t points_[NUM];
        int concaveId_;

        void findConcaveV();
    };
}

#endif
