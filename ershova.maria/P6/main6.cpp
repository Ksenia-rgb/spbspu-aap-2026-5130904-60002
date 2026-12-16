#include <iostream>
#include <algorithm>
#include <stdexcept>

#include "../common/concave.hpp"
#include "../common/ellipse.hpp"
#include "../common/rectangle.hpp"
#include "composite-shape.hpp"

namespace
{
    const double NUM1 = 2.0;

    const ershova::point_t R1 = { 0.0, 0.0 };
    const double R2 = 6.0;
    const double R3 = 4.0;

    const ershova::point_t E1 = { 8.0, 2.0 };
    const double E2 = 2.0;
    const double E3 = 3.0;

    const ershova::point_t C1 = { 0.0, 0.0 };
    const ershova::point_t C2 = { 4.0, 0.0 };
    const ershova::point_t C3 = { 1.0, 1.0 };
    const ershova::point_t C4 = { 0.0, 4.0 };
}

namespace ershova
{
    void appendShape(CompositeShape& shapes, Shape* shape)
    {
        try
        {
            shapes.append(shape);
        }
        catch (...)
        {
            delete shape;
            throw;
        }
    }

    void scaleToPoint(Shape& shape, point_t point, double factor)
    {
        const point_t current_center = shape.getFrameRect().pos;

        const double move_x = point.x - current_center.x;
        const double move_y = point.y - current_center.y;

        shape.move(move_x, move_y);
        shape.scale(factor);

        const double return_x = (current_center.x - point.x) * factor;
        const double return_y = (current_center.y - point.y) * factor;

        shape.move(return_x, return_y);
    }

    double getTotalArea(const CompositeShape& shapes)
    {
        double total = 0.0;

        for (std::size_t i = 0; i < shapes.size(); ++i)
        {
            total += shapes.at(i).getArea();
        }

        return total;
    }
    rectangle_t getTotalFrameRect(const CompositeShape& shapes)
    {
        if (shapes.empty())
        {
            throw std::invalid_argument("Error: No figures");
        }

        const rectangle_t first = shapes.first().getFrameRect();

        double min_x = first.pos.x - first.width / NUM1;
        double max_x = first.pos.x + first.width / NUM1;
        double min_y = first.pos.y - first.height / NUM1;
        double max_y = first.pos.y + first.height / NUM1;

        for (std::size_t i = 1; i < shapes.size(); ++i)
        {
            const rectangle_t frame = shapes.at(i).getFrameRect();

            const double left = frame.pos.x - frame.width / NUM1;
            const double right = frame.pos.x + frame.width / NUM1;
            const double bottom = frame.pos.y - frame.height / NUM1;
            const double top = frame.pos.y + frame.height / NUM1;

            min_x = std::min(min_x, left);
            max_x = std::max(max_x, right);
            min_y = std::min(min_y, bottom);
            max_y = std::max(max_y, top);
        }

        rectangle_t all_frame = {
            max_x - min_x,
            max_y - min_y,
            {(min_x + max_x) / NUM1, (min_y + max_y) / NUM1}
        };

        return all_frame;
    }
    void printFigures(const CompositeShape& shapes)
    {
        for (std::size_t i = 0; i < shapes.size(); ++i)
        {
            std::cout << "Shape " << i + 1 << ":\n";
            std::cout << "Area: " << shapes.at(i).getArea() << '\n';

            const rectangle_t rect = shapes.at(i).getFrameRect();

            std::cout << "Frame Rectangle:\n";
            std::cout << "width: " << rect.width << '\n';
            std::cout << "height: " << rect.height << '\n';
            std::cout << "center: (" << rect.pos.x
                << ", " << rect.pos.y << ")\n";
        }

        std::cout << "Total Area: " << getTotalArea(shapes) << '\n';

        const rectangle_t total_rect = getTotalFrameRect(shapes);

        std::cout << "Total Frame Rectangle:\n";
        std::cout << "width: " << total_rect.width << '\n';
        std::cout << "height: " << total_rect.height << '\n';
        std::cout << "center: (" << total_rect.pos.x
            << ", " << total_rect.pos.y << ")\n";


    }

    int main()
    {
        ershova::CompositeShape shapes;

        try
        {
            ershova::appendShape(
                shapes,
                new ershova::Rectangle(R1, R2, R3)
            );

            ershova::appendShape(
                shapes,
                new ershova::Ellipse(E1, E2, E3)
            );

            ershova::appendShape(
                shapes,
                new ershova::Concave(C1, C2, C3, C4)
            );

            std::cout << "Before:\n";
            ershova::printFigures(shapes);

            std::cout << "Write point (x, y):\n";

            ershova::point_t point;
            double factor = 0.0;

            std::cin >> point.x >> point.y;

            if (std::cin.fail())
            {
                throw std::invalid_argument("Error: Need numbers");
            }

            std::cout << "Write factor:\n";

            std::cin >> factor;

            if (std::cin.fail() || factor <= 0.0)
            {
                throw std::invalid_argument("Error: Factor must be positive");
            }

            for (std::size_t i = 0; i < shapes.size(); ++i)
            {
                ershova::scaleToPoint(shapes.at(i), point, factor);
            }

            std::cout << "After:\n";
            ershova::printFigures(shapes);
        }
        catch (const std::exception& e)
        {
            std::cerr << "Error: " << e.what() << '\n';
            return 1;
        }

        return 0;
    }
}