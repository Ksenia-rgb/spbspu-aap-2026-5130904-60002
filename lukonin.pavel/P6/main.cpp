#include "compositeShape.hpp"
#include <iostream>
#include <stdexcept>
#include "../common/rectangle.hpp"
#include "../common/ring.hpp"
#include "../common/xquare.hpp"

namespace lukonin
{
  const size_t len = 3;

  void print(const CompositeShape& comp)
  {
    double sum_area = 0;
    for (size_t i = 0; i < comp.size(); i++)
    {
      std::cout << "Area №" << i + 1 << " = " << comp.at(i).getArea() << "\n\n";
      sum_area += comp.at(i).getArea();
    }
    std::cout << "Sum Area" << " = " << sum_area << "\n\n";

    double res_left = comp.at(0).getFrameRect().pos.x - comp.at(0).getFrameRect().width / 2;
    double res_right = comp.at(0).getFrameRect().pos.x + comp.at(0).getFrameRect().width / 2;
    double res_top = comp.at(0).getFrameRect().pos.y + comp.at(0).getFrameRect().height / 2;
    double res_bottom = comp.at(0).getFrameRect().pos.y - comp.at(0).getFrameRect().height / 2;
    for (size_t i = 0; i < comp.size(); i++)
    {
      std::cout << "Frame Rect №" << i + 1;
      std::cout << ": width = " << comp.at(i).getFrameRect().width;
      std::cout << ", height = " << comp.at(i).getFrameRect().height;
      std::cout << ", pos = (" << comp.at(i).getFrameRect().pos.x << ", " << comp.at(i).getFrameRect().pos.y << ")\n";
      std::cout << "\n";

      const double left = comp.at(i).getFrameRect().pos.x - comp.at(i).getFrameRect().width / 2;
      const double right = comp.at(i).getFrameRect().pos.x + comp.at(i).getFrameRect().width / 2;
      const double top = comp.at(i).getFrameRect().pos.y + comp.at(i).getFrameRect().height / 2;
      const double bottom = comp.at(i).getFrameRect().pos.y - comp.at(i).getFrameRect().height / 2;

      if (left < res_left)
      {
        res_left = left;
      }
      if (right > res_right)
      {
        res_right = right;
      }
      if (top > res_top)
      {
        res_top = top;
      }
      if (bottom < res_bottom)
      {
        res_bottom = bottom;
      }
    }

    std::cout << "All Frame Rect";
    std::cout << ": width = " << res_right - res_left;
    std::cout << ", height = " << res_top - res_bottom;
    std::cout << ", pos = (" << (res_right + res_left) / 2 << ", " << (res_top + res_bottom) / 2 << ")\n";
    std::cout << "\n";
  }

  void scaleAll(CompositeShape& comp, double factor, point_t pos)
  {
    for (size_t i = 0; i < comp.size(); i++)
    {
      comp.at(i).scale(factor);
      const lukonin::point_t old_pos = comp.at(i).getFrameRect().pos;
      comp.at(i).move(pos);
      const lukonin::point_t new_pos = comp.at(i).getFrameRect().pos;
      comp.at(i).move((old_pos.x - new_pos.x) * factor, (old_pos.y - new_pos.y) * factor);
    }
  }
}

int main()
{
  try
  {
    const double rect_w = 5.5;
    const double rect_h = 10.0;
    const lukonin::point_t rect_pos{1.0, 1.5};

    const double xq_diag = 12.5;
    const lukonin::point_t xq_pos{5.5, 2.5};

    const double ring_r1 = 5.0;
    const double ring_r2 = 6.0;
    const lukonin::point_t ring_pos{1.0, 1.0};

    lukonin::CompositeShape comp{};
    comp.append(new lukonin::Rectangle(rect_w, rect_h, rect_pos));
    comp.append(new lukonin::Xquare(xq_diag, xq_pos));
    comp.append(new lukonin::Ring(ring_r1, ring_r2, ring_pos));

    lukonin::print(comp);

    double factor = 0;
    lukonin::point_t pos{0, 0};

    std::cout << "Pos.x: ";
    std::cin >> pos.x;
    std::cout << "Pos.y: ";
    std::cin >> pos.y;
    std::cout << "Factor: ";
    std::cin >> factor;

    if (std::cin.fail())
    {
      std::cerr << "INVALID_INPUT\n";
      return 2;
    }

    lukonin::scaleAll(comp, factor, pos);

    lukonin::print(comp);
  }
  catch (const std::invalid_argument& e)
  {
    std::cerr << e.what() << "\n";
    return 1;
  }
  catch (...)
  {
    std::cerr << "ERROR\n";
    return 3;
  }

  return 0;
}
