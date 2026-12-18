#include <iostream>
#include <stdexcept>
#include "../common/rectangle.hpp"
#include "../common/ring.hpp"
#include "../common/xquare.hpp"

namespace lukonin
{
  const size_t len = 3;

  void print(Shape** arr)
  {
    double sum_area = 0;
    for (size_t i = 0; i < len; i++)
    {
      std::cout << "Area №" << i + 1 << " = " << arr[i]->getArea() << "\n\n";
      sum_area += arr[i]->getArea();
    }
    std::cout << "Sum Area" << " = " << sum_area << "\n\n";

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

      const double left = arr[i]->getFrameRect().pos.x - arr[i]->getFrameRect().width / 2;
      const double right = arr[i]->getFrameRect().pos.x + arr[i]->getFrameRect().width / 2;
      const double top = arr[i]->getFrameRect().pos.y + arr[i]->getFrameRect().height / 2;
      const double bottom = arr[i]->getFrameRect().pos.y - arr[i]->getFrameRect().height / 2;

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

  void scaleAll(Shape** arr, double factor, point_t pos)
  {
    for (size_t i = 0; i < lukonin::len; i++)
    {
      arr[i]->scale(factor);
      const lukonin::point_t old_pos = arr[i]->getFrameRect().pos;
      arr[i]->move(pos);
      const lukonin::point_t new_pos = arr[i]->getFrameRect().pos;
      arr[i]->move((old_pos.x - new_pos.x) * factor, (old_pos.y - new_pos.y) * factor);
    }
  }
}

int main()
{
  lukonin::Shape** arr = nullptr;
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

    arr = new lukonin::Shape*[lukonin::len];
    arr[0] = new lukonin::Rectangle(rect_w, rect_h, rect_pos);
    arr[1] = new lukonin::Xquare(xq_diag, xq_pos);
    arr[2] = new lukonin::Ring(ring_r1, ring_r2, ring_pos);

    lukonin::print(arr);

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
      for (size_t i = 0; i < lukonin::len; i++)
      {
        delete arr[i];
      }
      delete[] arr;
      arr = nullptr;
      return 2;
    }

    lukonin::scaleAll(arr, factor, pos);

    lukonin::print(arr);

    for (size_t i = 0; i < lukonin::len; i++)
    {
      delete arr[i];
    }
    delete[] arr;
    arr = nullptr;
  }
  catch (const std::invalid_argument& e)
  {
    std::cerr << e.what() << "\n";
    for (size_t i = 0; i < lukonin::len; i++)
    {
      delete arr[i];
    }
    delete[] arr;
    arr = nullptr;
    return 1;
  }
  catch (...)
  {
    std::cerr << "ERROR\n";
    for (size_t i = 0; i < lukonin::len; i++)
    {
      delete arr[i];
    }
    delete[] arr;
    arr = nullptr;
    return 3;
  }

  return 0;
}
