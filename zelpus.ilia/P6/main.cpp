#include <algorithm>
#include <iostream>
#include <stdexcept>

#include "../common/diamond.hpp"
#include "../common/ellipse.hpp"
#include "../common/rectangle.hpp"
#include "../common/shape.hpp"
#include "composite-shape.hpp"

namespace {
  const double one = 1.0;
  const double two = 2.0;
  const double three = 3.0;
  const double four = 4.0;

  namespace zelpus {
    void appendShape(CompositeShape &shapes, Shape *const shape)
    {
      try {
        shapes.append(shape);
      } catch (...) {
        delete shape;
        throw;
      }
    }

    void scaleAbout(CompositeShape &shapes, const point_t &c, double k)
    {
      if (k <= 0.0) {
        throw std::invalid_argument("scale factor must be positive");
      }
      for (size_t i = 0; i < shapes.size(); ++i) {
        Shape &shape = shapes.get(i);
        const point_t prev = shape.getFrameRect().pos;
        shape.move(c);
        const double dx = c.x - prev.x;
        const double dy = c.y - prev.y;
        shape.scale(k);
        shape.move(-dx * k, -dy * k);
      }
    }

    rectangle_t totalFrame(const CompositeShape &shapes)
    {
      if (shapes.empty()) {
        throw std::invalid_argument("no shapes");
      }
      rectangle_t f = shapes.first().getFrameRect();
      double min_x = f.pos.x - f.width / two;
      double max_x = f.pos.x + f.width / two;
      double min_y = f.pos.y - f.height / two;
      double max_y = f.pos.y + f.height / two;
      for (size_t i = 1; i < shapes.size(); ++i) {
        f = shapes.get(i).getFrameRect();
        min_x = std::min(min_x, f.pos.x - f.width / two);
        max_x = std::max(max_x, f.pos.x + f.width / two);
        min_y = std::min(min_y, f.pos.y - f.height / two);
        max_y = std::max(max_y, f.pos.y + f.height / two);
      }
      return {max_x - min_x, max_y - min_y, {(min_x + max_x) / two, (min_y + max_y) / two}};
    }

    void printFrame(const rectangle_t &f)
    {
      std::cout << "  frame: width=" << f.width << " height=" << f.height << " center=(" << f.pos.x << ", " << f.pos.y
                << ")\n";
    }

    void printAll(const CompositeShape &shapes)
    {
      double sum = 0.0;
      for (size_t i = 0; i < shapes.size(); ++i) {
        const double a = shapes.get(i).getArea();
        sum += a;
        std::cout << "shape " << i << ": area=" << a << "\n";
        printFrame(shapes.get(i).getFrameRect());
      }
      std::cout << "total area: " << sum << "\n";
      std::cout << "total";
      printFrame(totalFrame(shapes));
    }

    int main()
    {
      int rc = 0;
      zelpus::CompositeShape shapes;
      try {
        zelpus::appendShape(shapes, new zelpus::Ellipse(zelpus::point_t{-two, three}, three, one));
        zelpus::appendShape(shapes, new zelpus::Rectangle(zelpus::point_t{-two, one}, two, three));
        zelpus::appendShape(shapes, new zelpus::Rectangle(zelpus::point_t{0.0, 0.0}, four, two));
        zelpus::appendShape(shapes, new zelpus::Diamond(zelpus::point_t{two, one}, four, four));
        zelpus::appendShape(shapes, new zelpus::Diamond(zelpus::point_t{one, four}, two, four));

        zelpus::point_t c{0.0, 0.0};
        double k = 0.0;
        std::cout << "Enter point coordinates and factor: ";
        if (!(std::cin >> c.x >> c.y >> k)) {
          throw std::invalid_argument("invalid input");
        }
        std::cout << "before:\n";
        zelpus::printAll(shapes);
        zelpus::scaleAbout(shapes, c, k);
        std::cout << "after:\n";
        zelpus::printAll(shapes);
      } catch (const std::exception &e) {
        std::cerr << "Error: " << e.what() << "\n";
        rc = 1;
      }
      return rc;
    }
