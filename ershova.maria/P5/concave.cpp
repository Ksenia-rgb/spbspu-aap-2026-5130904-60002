#include "concave.hpp"

namespace ershova
{
    double cross(point_t a, point_t b, point_t c)
    {
        return (b.x - a.x) * (c.y - b.y) - (b.y - a.y) * (c.x - b.x);
    }

    Concave::Concave(point_t a, point_t b, point_t c, point_t d) :
        points_{ a, b, c, d },
        concaveId_(0)
    {
        findConcaveV();
    }

    void Concave::findConcaveV()
    {
        double firstCross = cross(points_[0], points_[1], points_[2]);
        int sign;
        if (firstCross >= 0.0)
        {
            sign = 1;
        }
        else
        {
            sign = -1;
        }
        concaveId_ = 0;

        for (int i = 0; i < 4; ++i)
        {
            int next = (i + 1) % 4;
            int afterNext = (i + 2) % 4;
            double curCross = cross(points_[i], points_[next], points_[afterNext]);

            if (curCross * sign < 0.0)
            {
                concaved_ = next;
                return;
            }
        }
    }

    double Concave::getArea() const
    {
        double twiceArea = 0.0;

        for (int i = 0; i < 4; ++i)
        {
            int next = (i + 1) % 4;
            twiceArea += points_[i].x * points_[next].y - points_[next].x * points_[i].y;
        }
        if (twiceArea < 0.0)
        {
            twiceArea = -twiceArea;
        }
        return twiceArea / 2.0;
    }

    rectangle_t Concave::getFrameRect() const
    {
        double minX = points_[0].x;
        double maxX = points_[0].x;
        double minY = points_[0].y;
        double maxY = points_[0].y;

        for (int i = 1; i < 4; ++i)
        {
            if (points_[i].x < minX)
            {
                minX = points_[i].x;
            }
            if (points_[i].x > maxX)
            {
                maxX = points_[i].x;
            }
            if (points_[i].y < minY)
            {
                minY = points_[i].y;
            }
            if (points_[i].y > maxY)
            {
                maxY = points_[i].y;
            }
        return { maxX - minX, maxY - minY, {(minX + maxX) / 2.0, (minY + maxY) / 2.0} };
    }
    void Concave::move(point_t point)
    {
        double dx = point.x - points_[concaveIndex_].x;
        double dy = point.y - points_[concaveIndex_].y;
        move(dx, dy);
    }
    void Concave::move(double dx, double dy)
    {
        for (int i = 0; i < 4; ++i)
        {
            points_[i].x += dx;
            points_[i].y += dy;
        }
    }
    void Concave::scale(double factor)
    {
        point_t center = getCenter();

        for (int i = 0; i < 4; ++i)
        {
            points_[i].x = center.x + (points_[i].x - center.x) * factor;
            points_[i].y = center.y + (points_[i].y - center.y) * factor;
        }
    }
    point_t Concave::getCenter() const
    {
        return points_[concaveId_];
    }
}