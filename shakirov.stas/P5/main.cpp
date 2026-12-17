#include <iostream>
#include <stdexcept>
#include "rectangle.hpp"
#include "ring.hpp"
#include "ellipse.hpp"

namespace shakirov {
  const std::size_t TOTAL = 3;

  void freeAll(Shape* items[], std::size_t n)
  {
    for (std::size_t k = 0; k < n; ++k) {
      delete items[k];
      items[k] = nullptr;
    }
  }

  void showAreas(Shape* items[], std::size_t n)
  {
    double sum = 0.0;
    for (std::size_t k = 0; k < n; ++k) {
      const double a = items[k]->getArea();
      sum += a;
      std::cout << "Figure " << k + 1 << ", area = " << a << "\n";
    }
    std::cout << "Total area = " << sum << "\n\n";
  }

  void showBoxes(Shape* items[], std::size_t n)
  {
    double minX = 0, maxX = 0, minY = 0, maxY = 0;
    for (std::size_t k = 0; k < n; ++k) {
      const rectangle_t fr = items[k]->getFrameRect();
      const double x1 = fr.pos.x - fr.width / 2;
      const double x2 = fr.pos.x + fr.width / 2;
      const double y1 = fr.pos.y - fr.height / 2;
      const double y2 = fr.pos.y + fr.height / 2;

      std::cout << "Figure " << k + 1 << " box: w = " << fr.width << ", h = " << fr.height << ", center = (" << fr.pos.x
                << ", " << fr.pos.y << ")\n";

      if (k == 0) {
        minX = x1;
        maxX = x2;
        minY = y1;
        maxY = y2;
      } else {
        if (x1 < minX) {
          minX = x1;
        }
        if (x2 > maxX) {
          maxX = x2;
        }
        if (y1 < minY) {
          minY = y1;
        }
        if (y2 > maxY) {
          maxY = y2;
        }
      }
    }
    std::cout << "Common box: w = " << maxX - minX << ", h = " << maxY - minY << ", center = (" << (minX + maxX) / 2
              << ", " << (minY + maxY) / 2 << ")\n\n";
  }

  void stretchAbout(Shape* items[], std::size_t n, double k, point_t anchor)
  {
    for (std::size_t i = 0; i < n; ++i) {
      items[i]->scale(k);
      const point_t c = items[i]->getFrameRect().pos;
      items[i]->move(anchor);
      items[i]->move((c.x - anchor.x) * k, (c.y - anchor.y) * k);
    }
  }
}

int main()
{
  Shape* items[shakirov::TOTAL] = {nullptr, nullptr, nullptr};

  try {
    items[0] = new Rectangle(5.5, 10.0, point_t{1.0, 1.5});
    items[1] = new Ellipse(point_t{5.5, 2.5}, 6.0, 4.0);
    items[2] = new Ring(point_t{1.0, 1.0}, 5.0, 6.0);

    shakirov::showAreas(items, shakirov::TOTAL);
    shakirov::showBoxes(items, shakirov::TOTAL);

    point_t anchor{0.0, 0.0};
    double k = 0.0;

    std::cout << "Anchor x: ";
    std::cin >> anchor.x;
    std::cout << "Anchor y: ";
    std::cin >> anchor.y;
    std::cout << "Coefficient: ";
    std::cin >> k;

    if (std::cin.fail()) {
      std::cerr << "INVALID_INPUT\n";
      shakirov::freeAll(items, shakirov::TOTAL);
      return 2;
    }

    shakirov::stretchAbout(items, shakirov::TOTAL, k, anchor);

    shakirov::showAreas(items, shakirov::TOTAL);
    shakirov::showBoxes(items, shakirov::TOTAL);
  } catch (const std::invalid_argument& ex) {
    std::cerr << ex.what() << "\n";
    shakirov::freeAll(items, shakirov::TOTAL);
    return 1;
  } catch (...) {
    std::cerr << "ERROR\n";
    shakirov::freeAll(items, shakirov::TOTAL);
    return 3;
  }

  shakirov::freeAll(items, shakirov::TOTAL);
  return 0;
}
