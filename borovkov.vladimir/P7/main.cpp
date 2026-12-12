#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <iomanip>
#include <limits>
#include <string>
#include <iomanip>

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
    std::cout << std::fixed << std::setprecision(1);
    std::cout << composite.getArea();

    for (size_t i = 0; i < composite.size(); i++)
    {
      const rectangle_t rect = composite.get(i).getFrameRect();
      const double x_min = rect.pos.x - rect.width / 2.0;
      const double y_min = rect.pos.y - rect.height / 2.0;
      const double x_max = rect.pos.x + rect.width / 2.0;
      const double y_max = rect.pos.y + rect.height / 2.0;

      std::cout << " " << x_min << " " << y_min << " " << x_max << " " << y_max;
    }
    std::cout << "\n";
  }
}

int main()
{
  borovkov::CompositeShape composite;
  try
  {
    std::string name;
    bool has_errors = false;
    bool has_scale = false;
    double factor = 1.0;
    double sx = 0.0, sy = 0.0;

    while (std::cin >> name)
    {
      if (name == "SCALE")
      {
        if (std::cin >> sx >> sy >> factor && factor > 0.0)
        {
          has_scale = true;
          break;
        }
        else
        {
          std::cerr << "Invalid SCALE parameters\n";
          return 1;
        }
      }
      else if (name == "RECTANGLE")
      {
        double x1 = 0.0, y1 = 0.0, x2 = 0.0, y2 = 0.0;
        if (std::cin >> x1 >> y1 >> x2 >> y2 && x1 < x2 && y1 < y2)
        {
          borovkov::appendShape(composite, new borovkov::Rectangle({x1, y1}, {x2, y2}));
        }
        else
        {
          has_errors = true;
          std::cin.clear();
          std::cin.ignore(std::numeric_limits< std::streamsize >::max(), '\n');
        }
      }
      else if (name == "RING")
      {
        double x = 0.0, y = 0.0, r_out = 0.0, r_in = 0.0;
        if (std::cin >> x >> y >> r_out >> r_in && r_in > 0.0 && r_out > r_in)
        {
          borovkov::appendShape(composite, new borovkov::Ring(r_out, r_in, {x, y}));
        }
        else
        {
          has_errors = true;
          std::cin.clear();
          std::cin.ignore(std::numeric_limits< std::streamsize >::max(), '\n');
        }
      }
      else if (name == "DIAMOND")
      {
        double x1 = 0.0, y1 = 0.0, x2 = 0.0, y2 = 0.0, x3 = 0.0, y3 = 0.0;
        if (std::cin >> x1 >> y1 >> x2 >> y2 >> x3 >> y3)
        {
          try
          {
            borovkov::appendShape(composite, new borovkov::Diamond(x1, y1, x2, y2, x3, y3));
          }
          catch (const std::exception&)
          {
            has_errors = true;
          }
        }
        else
        {
          has_errors = true;
          std::cin.clear();
          std::cin.ignore(std::numeric_limits< std::streamsize >::max(), '\n');
        }
      }
      else
      {
        std::cin.ignore(std::numeric_limits< std::streamsize >::max(), '\n');
      }
    }

    if (!has_scale)
    {
      std::cerr << "SCALE command not found\n";
      return 1;
    }

    borovkov::printShapes(composite);

    composite.scale(factor, {sx, sy});

    borovkov::printShapes(composite);

    composite.clear();

    if (has_errors)
    {
      std::cerr << "Warning: some supported shapes had invalid descriptions\n";
    }
  }
  catch (const std::exception& e)
  {
    composite.clear();
    std::cerr << "Error: " << e.what() << "\n";
    return 1;
  }
  return 0;
}
