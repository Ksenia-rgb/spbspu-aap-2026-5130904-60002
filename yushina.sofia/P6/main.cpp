#include <iomanip>
#include <iostream>
#include <stdexcept>

#include "composite-shape.hpp"
#include <ellipse.hpp>
#include <rectangle.hpp>
#include <triangle.hpp>

namespace
{
  void printShapeInfo(const yushina::Shape &shape, const char *name)
  {
    const yushina::rectangle_t frame = shape.getFrameRect();
    std::cout << name << ":\n";
    std::cout << "  Area: " << shape.getArea() << '\n';
    std::cout << "  Frame center: (" << frame.pos.x << ", " << frame.pos.y << ")\n";
    std::cout << "  Width: " << frame.width << ", height: " << frame.height << "\n";
  }

  void printCompositeInfo(const yushina::CompositeShape &shape, const char *title)
  {
    std::cout << "\n" << title << '\n';
    for (std::size_t i = 0; i < shape.size(); ++i)
    {
      std::cout << "Figure " << i + 1 << ":\n";
      printShapeInfo(shape.at(i), "  Shape");
    }

    std::cout << "Total area: " << shape.getArea() << '\n';
    const yushina::rectangle_t frame = shape.getFrameRect();
    std::cout << "Overall frame center: (" << frame.pos.x << ", " << frame.pos.y << ")\n";
    std::cout << "Overall frame width: " << frame.width << ", height: " << frame.height << "\n";
  }
}

int main()
{
  try
  {
    yushina::Rectangle rectangle({0.0, 0.0}, 8.0, 4.0);
    yushina::Ellipse ellipse({7.0, 2.0}, 3.0, 2.0);
    yushina::Triangle triangle({-4.0, -2.0}, {-1.0, -2.0}, {-3.0, 3.0});

    yushina::CompositeShape composite;
    composite.append(rectangle);
    composite.append(ellipse);
    composite.prepend(triangle);

    printCompositeInfo(composite, "Before scaling:");

    yushina::point_t scaling_center{};
    double coefficient = 1.0;

    std::cout << "\nEnter scaling center (x y): ";
    if (!(std::cin >> scaling_center.x >> scaling_center.y))
    {
      std::cerr << "Error: invalid scaling center\n";
      return 1;
    }

    std::cout << "Enter scale coefficient (k > 0): ";
    if (!(std::cin >> coefficient) || coefficient <= 0.0)
    {
      std::cerr << "Error: invalid scale coefficient\n";
      return 1;
    }

    const yushina::point_t old_center = composite.getFrameRect().pos;
    composite.scale(coefficient);
    composite.move((coefficient - 1.0) * (old_center.x - scaling_center.x),
        (coefficient - 1.0) * (old_center.y - scaling_center.y));

    printCompositeInfo(composite, "After scaling:");

    yushina::CompositeShape copied(composite);
    std::cout << "\nCopy test: copied composite contains " << copied.size() << " figures.\n";

    yushina::CompositeShape moved(std::move(copied));
    std::cout << "Move test: moved composite contains " << moved.size()
              << " figures; source is empty: " << std::boolalpha << copied.empty() << ".\n";
  }
  catch (const std::exception &error)
  {
    std::cerr << "Error: " << error.what() << '\n';
    return 1;
  }
  return 0;
}
