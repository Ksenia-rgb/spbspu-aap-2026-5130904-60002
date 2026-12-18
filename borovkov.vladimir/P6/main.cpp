#include <cstddef>
#include <iostream>
#include <stdexcept>

#include "../common/base-types.hpp"
#include "../common/diamond.hpp"
#include "../common/rectangle.hpp"
#include "../common/ring.hpp"
#include "../common/shape.hpp"
#include "../common/composite-shape.hpp"

namespace borovkov
{
  void appendShape(CompositeShape& composite, Shape* shape)
  {
    try
    {
      composite.append(shape);
    }
    catch (...)
    {
      delete shape;
      throw;
    }
  }

  void printShapes(const CompositeShape& composite)
  {
    if (composite.size() == 0)
    {
      throw std::invalid_argument("Empty shapes array");
    }

    for (size_t i = 0; i < composite.size(); i++)
    {
      const rectangle_t rect = composite.get(i).getFrameRect();
      const double area = composite.get(i).getArea();
      std::cout << "Area: " << area << " ";
      std::cout << "Bounding rectangle: width = " << rect.width;
      std::cout << ", height = " << rect.height;
      std::cout << ", center = (" << rect.pos.x << ", ";
      std::cout << rect.pos.y << ")\n";
    }

    const rectangle_t all_rect = composite.getFrameRect();
    std::cout << "All area: " << composite.getArea() << "\n";
    std::cout << "Bounding rectangle: width = " << all_rect.width;
    std::cout << ", height = " << all_rect.height;
    std::cout << ", center = (" << all_rect.pos.x;
    std::cout << ", " << all_rect.pos.y << ")\n";
  }
}

int main()
{
  borovkov::CompositeShape composite;
  try
  {
    const double rect_w = 10.0;
    const double rect_h = 5.0;
    const borovkov::point_t rect_pos{0.0, 0.0};

    const double diag_x = 4.0;
    const double diag_y = 6.0;
    const borovkov::point_t diag_pos{2.0, 3.0};

    const double r_out = 5.0;
    const double r_in = 2.0;
    const borovkov::point_t ring_pos{-5.0, -5.0};

    const borovkov::point_t p1{5.0, 0.0};
    const borovkov::point_t p2{10.0, -5.0};

    borovkov::appendShape(composite, new borovkov::Rectangle(rect_w, rect_h, rect_pos));
    borovkov::appendShape(composite, new borovkov::Diamond(diag_x, diag_y, diag_pos));
    borovkov::appendShape(composite, new borovkov::Ring(r_out, r_in, ring_pos));
    borovkov::appendShape(composite, new borovkov::Rectangle(p1, p2));

    std::cout << "Before scaling:\n";
    borovkov::printShapes(composite);

    double factor = 1.0;
    borovkov::point_t scale_center{0.0, 0.0};
    if (!(std::cin >> scale_center.x >> scale_center.y >> factor) || (factor <= 0.0))
    {
      throw std::invalid_argument("Incorrect input!!!");
    }
    std::cout << "\nScaling by factor " << factor << "\n\n";
    composite.scale(factor, scale_center);

    std::cout << "After scaling:\n";
    borovkov::printShapes(composite);

    composite.clear();
  }
  catch (const std::exception& e)
  {
    composite.clear();
    std::cerr << "Error: " << e.what() << "\n";
    return 1;
  }
  return 0;
}
