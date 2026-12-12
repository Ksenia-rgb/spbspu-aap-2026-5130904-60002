#include "io-utils.hpp"
#include <iomanip>
#include <ostream>
#include <stdexcept>

namespace ketov
{
  void scaleComposite(CompositeShape &shapes, point_t anchor, double factor)
  {
    if (factor <= 0.0)
    {
      throw std::invalid_argument("factor must be positive");
    }

    for (std::size_t i = 0; i < shapes.size(); i++)
    {
      const ketov::point_t f1 = shapes.get(i).getFrameRect().pos;
      shapes.get(i).move(anchor);
      shapes.get(i).scale(factor);
      const ketov::point_t f2 = shapes.get(i).getFrameRect().pos;

      const double dx = (anchor.x + (f1.x - anchor.x) * factor) - f2.x;
      const double dy = (anchor.y + (f1.y - anchor.y) * factor) - f2.y;
      shapes.get(i).move(dx, dy);
    }
  }

  void printShapesState(std::ostream &out, const CompositeShape &shapes)
  {
    const std::ios_base::fmtflags old_flags = out.flags();
    double sum_square = 0.0;
    for (std::size_t i = 0; i < shapes.size(); i++)
    {
      sum_square += shapes.get(i).getArea();
    }

    out << std::fixed << std::setprecision(1) << sum_square;
    for (std::size_t i = 0; i < shapes.size(); i++)
    {
      const rectangle_t frame = shapes.get(i).getFrameRect();
      out << " ";
      const double min_x = frame.pos.x - frame.width / 2.0;
      const double min_y = frame.pos.y - frame.height / 2.0;
      const double max_x = frame.pos.x + frame.width / 2.0;
      const double max_y = frame.pos.y + frame.height / 2.0;
      out << min_x << " " << min_y << " " << max_x << " " << max_y;
    }

    out.flags(old_flags);
  }
}
