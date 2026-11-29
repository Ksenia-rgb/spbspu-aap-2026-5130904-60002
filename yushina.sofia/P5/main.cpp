#include <iostream>

#include "ellipse.hpp"
#include "triangle.hpp"

namespace {
const int MAX_SHAPES = 10;

void printShapeInfo(yushina::Shape **shapes, int count) {
  double totalArea = 0.0;

  double minX =
      shapes[0]->getFrameRect().pos.x - shapes[0]->getFrameRect().width / 2.0;
  double maxX =
      shapes[0]->getFrameRect().pos.x + shapes[0]->getFrameRect().width / 2.0;

  double minY =
      shapes[0]->getFrameRect().pos.y - shapes[0]->getFrameRect().height / 2.0;
  double maxY =
      shapes[0]->getFrameRect().pos.y + shapes[0]->getFrameRect().height / 2.0;

  for (int i = 0; i < count; ++i) {
    double area = shapes[i]->getArea();
    totalArea += area;

    yushina::rectangle_t frame = shapes[i]->getFrameRect();

    std::cout << "Shape " << i + 1 << ":\n";
    std::cout << "  Area: " << area << "\n";

    std::cout << "  Frame: Center (" << frame.pos.x << ", " << frame.pos.y
              << "), "
              << "W: " << frame.width << ", H: " << frame.height << "\n";

    double left = frame.pos.x - frame.width / 2.0;
    double right = frame.pos.x + frame.width / 2.0;
    double bottom = frame.pos.y - frame.height / 2.0;
    double top = frame.pos.y + frame.height / 2.0;

    if (left < minX)
      minX = left;
    if (right > maxX)
      maxX = right;
    if (bottom < minY)
      minY = bottom;
    if (top > maxY)
      maxY = top;
  }

  std::cout << "Total Area: " << totalArea << "\n";

  std::cout << "Overall Frame:\n";
  std::cout << "  Center: (" << (minX + maxX) / 2.0 << ", "
            << (minY + maxY) / 2.0 << ")\n";

  std::cout << "  Width: " << maxX - minX << "\n";
  std::cout << "  Height: " << maxY - minY << "\n\n";
}
} // namespace

int main() {
  yushina::Shape *shapes[MAX_SHAPES];
  int count = 0;

  shapes[count++] = new yushina::Ellipse(yushina::point_t{0.0, 0.0}, 8.0, 3.0);

  shapes[count++] = new yushina::Triangle(yushina::point_t{0.0, 0.0},
                                          yushina::point_t{4.0, 0.0},
                                          yushina::point_t{0.0, 3.0});

  std::cout << "Before Scaling:\n";
  printShapeInfo(shapes, count);

  yushina::point_t scaleCenter{};
  double k = 1.0;

  std::cout << "Enter scaling center (x y): ";

  if (!(std::cin >> scaleCenter.x >> scaleCenter.y)) {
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
    yushina::rectangle_t frame = shapes[i]->getFrameRect();

    double dx = (k - 1.0) * (frame.pos.x - scaleCenter.x);
    double dy = (k - 1.0) * (frame.pos.y - scaleCenter.y);

    shapes[i]->scale(k);
    shapes[i]->move(dx, dy);
  }

  std::cout << "\nAfter Scaling:\n";
  printShapeInfo(shapes, count);

  for (int i = 0; i < count; ++i) {
    delete shapes[i];
  }

  return 0;
}
