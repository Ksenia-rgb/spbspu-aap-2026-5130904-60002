#include <iostream>

#include "rectangle.hpp"
#include "ellipse.hpp"
#include "concave.hpp"

namespace ershova
{
    void scaleToPoint(Shape* shape, point_t point, double factor)
    {
        point_t currentCenter = shape->getFrameRect().pos;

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

    rectangle_t getTotalFrameRect(Shape* figures[], int count)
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
    void printFigures(Shape* figures[], int count)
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
        std::cout << "Total Area: " << getTotalArea(figures, count) << "\n";

        rectangle_t total_rect = getTotalFrameRect(figures, count);
        std::cout << "Total Frame Rectangle: \n";
        std::cout << "width: " << total_rect.width << "\n";
        std::cout << "height: " << total_rect.height << "\n";
        std::cout << "center: (" << total_rect.pos.x << ", " << total_rect.pos.y << ")\n";
    }
    void deleteFigures(Shape* figures[], int count)
    {
        for (int i = 0; i < count; ++i)
        {
            delete figures[i];
        }
    }
}

int main()
{
    ershova::Shape* figures[] = {
      new ershova::Rectangle({ 0.0, 0.0 }, 6.0, 4.0),
      new ershova::Ellipse({ 8.0, 2.0 }, 3.0, 2.0),
      new ershova::Concave({ 0.0, 0.0 }, { 4.0, 0.0 }, { 1.0, 1.0 }, { 0.0, 4.0 })
    };

    const int figureCount = 3;
    std::cout << "Before: \n";
    ershova::printFigures(figures, figureCount);

    std::cout << "Write point (x, y): \n";
    ershova::point_t point;
    double factor;
    std::cin >> point.x >> point.y;
    if (std::cin.fail())
    {
        std::cerr << "ERROR: need numbers\n";
        ershova::deleteFigures(figures, figureCount);
        return 1;
    }
    std::cout << "Write factor: \n";
    std::cin >> factor;
    if (std::cin.fail() || factor <= 0.0)
    {
        std::cerr << "ERROR: must be positive number\n";
        ershova::deleteFigures(figures, figureCount);
        return 1;
    }
    for (int i = 0; i < figureCount; ++i)
    {
        ershova::scaleToPoint(figures[i], point, factor);
    }

    std::cout << "After: \n";
    ershova::printFigures(figures, figureCount);
    for (int i = 0; i < figureCount; ++i)
    {
      delete figures[i];
    }
    return 0;
}
