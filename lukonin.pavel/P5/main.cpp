#include <iostream>
#include "rectangle.hpp"
#include "ring.hpp"
#include "xquare.hpp"

namespace lukonin
{
  const size_t len = 3;

  void print(Shape** arr)
  {
    double sumArea = 0;
    for (size_t i = 0; i < len; i++)
    {
      std::cout << "Area №" << i + 1 << " = " << arr[i]->getArea() << "\n\n";
      sumArea += arr[i]->getArea();
    }
    std::cout << "Sum Area" << " = " << sumArea << "\n\n";

    double res_left = arr[0]->getFrameRect().pos.x - arr[0]->getFrameRect().width / 2;
    double res_right = arr[0]->getFrameRect().pos.x + arr[0]->getFrameRect().width / 2;
    double res_top = arr[0]->getFrameRect().pos.y + arr[0]->getFrameRect().height / 2;
    double res_bottom = arr[0]->getFrameRect().pos.y - arr[0]->getFrameRect().height / 2;
    for (size_t i = 0; i < len; i++)
    {
      std::cout << "Frame Rect №" << i + 1;
      std::cout << ": width = " << arr[i]->getFrameRect().width;
      std::cout << ", height = " << arr[i]->getFrameRect().height;
      std::cout << ", pos = (" << arr[i]->getFrameRect().pos.x << ", " << arr[i]->getFrameRect().pos.y << ")\n";
      std::cout << "\n";

      double left = arr[i]->getFrameRect().pos.x - arr[i]->getFrameRect().width / 2;
      double right = arr[i]->getFrameRect().pos.x + arr[i]->getFrameRect().width / 2;
      double top = arr[i]->getFrameRect().pos.y + arr[i]->getFrameRect().height / 2;
      double bottom = arr[i]->getFrameRect().pos.y - arr[i]->getFrameRect().height / 2;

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
      if (bottom > res_bottom)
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

  void scaleAll(Shape** arr, double factor, point_t pos)
  {
    for (size_t i = 0; i < lukonin::len; i++)
    {
      arr[i]->scale(factor);
      lukonin::point_t old_pos = arr[i]->getFrameRect().pos;
      arr[i]->move(pos);
      lukonin::point_t new_pos = arr[i]->getFrameRect().pos;
      arr[i]->move((old_pos.x - new_pos.x) * factor, (old_pos.y - new_pos.y) * factor);
    }
  }
}

int main()
{
  try
  {
    lukonin::Rectangle re(5.5, 10, {1, 1.5});
    lukonin::Xquare xq(12.5, {5.5, 2.5});
    lukonin::Ring ri(5, 6, {1, 1});
    lukonin::Shape* arr[lukonin::len]{&re, &xq, &ri};

    lukonin::print(arr);

    double factor = 0;
    lukonin::point_t pos{0, 0};

    std::cout << "Factor: ";
    std::cin >> factor;
    std::cout << "Pos.x: ";
    std::cin >> pos.x;
    std::cout << "Pos.y: ";
    std::cin >> pos.y;

    if (std::cin.fail())
    {
      std::cerr << "INVALID_INPUT\n";
      return 2;
    }

    lukonin::scaleAll(arr, factor, pos);

    lukonin::print(arr);
  }
  catch (std::invalid_argument &e)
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