#include <iostream>

#include "rectangle.hpp"
#include "ellipse.hpp"
#include "concave.hpp"
 
namespace ershova
{
    point_t getFigureCenter(Shape* shape)
    {
        Concave* concave = dynamic_cast<Concave*>(shape);

        if (concave != nullptr)
        {
            return concave->getCenter();
        }

        return shape->getFrameRect().pos;
    }

    void scaleToPoint(Shape* shape, point_t point, double factor)
    {
        point_t currentCenter = getFigureCenter(shape);

        double moveX = point.x - currentCenter.x;
        double moveY = point.y - currentCenter.y;

        shape->move(moveX, moveY);

        shape->scale(factor);
        
        double returnX = (currentCenter.x - point.x) * factor;
        double returnY = (currentCenter.y - point.y) * factor;
        shape->move(returnX, returnY);
    }
    double getTotalArea(Shape* figures[], int count)
    {
        double total = 0.0;
        for (int i = 0; i < count; ++i)
        {
            total += figures[i]->getArea();
        }
        return total;
    }

    rectangle_t getTotalFrameRect(const Shape* figures[], int count)
    {
        rectangle_t first = figures[0]->getFrameRect();
        double minX = first.pos.x - (first.width / 2.0);
        double maxX = first.pos.x + (first.width / 2.0);
        double minY = first.pos.y - (first.height / 2.0);
        double maxY = first.pos.y + (first.height / 2.0);

        for (int i = 0; i < count; i++)
        {
            rectangle_t frame = figures[i]->getFrameRect();
            double left = frame.pos.x - frame.width / 2.0;
            double right = frame.pos.x + frame.width / 2.0;
            double bottom = frame.pos.y - frame.height / 2.0;
            double top = frame.pos.y + frame.height / 2.0;

            if (left < minX)
            {
                minX = left;
            }
            if (right > maxX)
            {
                maxX = right;
            }
            if (bottom < minY)
            {
                minY = bottom;
            }
            if (top > maxY)
            {
                maxY = top;
            }
        }
        rectangle_t allFrame = { maxX - minX, maxY - minY, { (minX + maxX) / 2.0, (minY + maxY) / 2.0 } };
        return allFrame;
    }
    void printFigures(const Shape* figures[], int count)
    {
        for (int i = 0; i < count; i++)
        {
            std::cout << "Shape " << i + 1 << ": \n";
            std::cout << "Area: " << figures[i]->getArea() << "\n";

            rectangle_t rect = figures[i]->getFrameRect();
            std::cout << "Frame Rectangle: \n";
            std::cout << "width: " << rect.width << "\n";
            std::cout << "height: " << rect.height << "\n";
            std::cout << "center: (" << rect.pos.x << ", " << rect.pos.y << ")\n";
        }
        std::cout << "Total Area: " << getTotalArea(figures) << "\n";

        rectangle_t total_rect = getTotalFrameRect(figures);
        std::cout << "Total Frame Rectangle: \n";
        std::cout << "width: " << total_rect.width << "\n";
        std::cout << "height: " << total_rect.height << "\n";
        std::cout << "center: (" << total_rect.pos.x << ", " << total_rect.pos.y << ")\n";
    }
}

int main()
{
    ershova::Rectangle rectangle({ 0.0, 0.0 }, 6.0, 4.0);
    ershova::Ellipse ellipse({ 8.0, 2.0 }, 3.0, 2.0);
    ershova::Concave concave({ 0.0, 0.0 }, { 4.0, 0.0 }, { 1.0, 1.0 }, { 0.0, 4.0 });

    ershova::Shape* figures[] = { &rectangle, &ellipse, &concave };
    const int figureCount = 3;
    std::cout << , "Before: \n"
    ershova::printFigures(figures, figureCount);

    std::cout << "Write point (x, y): \n";
    if (!(std::cin >> point.x >> point.y)
    {
        std::cerr << "ERROR: need numbers\n";
        return 1;
    }

    std::cout << "Write factor: \n";
    if (!(std::cin >> factor) || factor <= 0.0)
    {
        std::cerr << "ERROR: must be positive number\n";
        return 1;
    }

    for (int i = 0; i < figureCount; ++i)
    {
        ershova::scaleToPoint(figures[i], point, factor);
    }

    std::cout << , "After: \n"
    ershova::printFigures(figures, figureCount);

    return 0;
}