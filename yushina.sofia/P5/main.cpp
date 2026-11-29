#include <iostream>

#include "ellipse.hpp"
#include "triangle.hpp"

namespace {
const int max_shapes = 10;

void print_shape_info(yushina::Shape **shapes, int count) {
  double total_area = 0.0;

  double min_x =
      shapes[0]->getFrameRect().pos.x - shapes[0]->getFrameRect().width / 2.0;
  double max_x =
      shapes[0]->getFrameRect().pos.x + shapes[0]->getFrameRect().width / 2.0;

  double min_y =
      shapes[0]->getFrameRect().pos.y - shapes[0]->getFrameRect().height / 2.0;
  double max_y =
      shapes[0]->getFrameRect().pos.y + shapes[0]->getFrameRect().height / 2.0;

  for (int i = 0; i < count; ++i) {
    const double area = shapes[i]->getArea();
    total_area += area;

    const yushina::rectangle_t frame = shapes[i]->getFrameRect();

    std::cout << "Shape " << i + 1 << ":\n";
    std::cout << "  Area: " << area << "\n";

    std::cout << "  Frame: Center ("
                << frame.pos.x << ", " << frame.pos.y << "), "
                << "W: " << frame.width
                << ", H: " << frame.height << "\n";

    const double left = frame.pos.x - frame.width / 2.0;
    const double right = frame.pos.x + frame.width / 2.0;
    const double bottom = frame.pos.y - frame.height / 2.0;
    const double top = frame.pos.y + frame.height / 2.0;

    if (left < min_x) {
      min_x = left;
    }
    if (right > max_x) {
      max_x = right;
    }
    if (bottom < min_y) {
      min_y = bottom;
    }
    if (top > max_y) {
      max_y = top;
    }
  }

  std::cout << "Total Area: " << total_area << "\n";

  std::cout << "Overall Frame:\n";
  std::cout << "  Center: (" << (min_x + max_x) / 2.0 << ", "
            << (min_y + max_y) / 2.0 << ")\n";

  std::cout << "  Width: " << max_x - min_x << "\n";
  std::cout << "  Height: " << max_y - min_y << "\n\n";
}
} // namespace

int main() {
  yushina::Shape *shapes[max_shapes];
  int count = 0;

  shapes[count++] = new yushina::Ellipse(yushina::point_t{0.0, 0.0}, 8.0, 3.0);

  shapes[count++] = new yushina::Triangle(yushina::point_t{0.0, 0.0},
                                          yushina::point_t{4.0, 0.0},
                                          yushina::point_t{0.0, 3.0});

  std::cout << "Before Scaling:\n";
  print_shape_info(shapes, count);

  yushina::point_t scale_center{};
  double k = 1.0;

  std::cout << "Enter scaling center (x y): ";

  if (!(std::cin >> scale_center.x >> scale_center.y)) {
    std::cerr << "Error: invalid scaling center\n";

    for (int i = 0; i < count; ++i) {
      delete shapes[i];
    }

    return 1;
  }

  std::cout << "Enter scale coefficient (k > 0): ";

  if (!(std::cin >> k) || k <= 0.0) {
    std::cerr << "Error: invalid scale coefficient\n";

    for (int i = 0; i < count; ++i) {
      delete shapes[i];
    }

    return 1;
  }

  for (int i = 0; i < count; ++i) {
    const yushina::rectangle_t frame = shapes[i]->getFrameRect();

    const double dx = (k - 1.0) * (frame.pos.x - scale_center.x);
    const double dy = (k - 1.0) * (frame.pos.y - scale_center.y);

    shapes[i]->scale(k);
    shapes[i]->move(dx, dy);
  }

  std::cout << "\nAfter Scaling:\n";
  print_shape_info(shapes, count);

  for (int i = 0; i < count; ++i) {
    delete shapes[i];
  }

  return 0;
}
