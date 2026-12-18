#include "../common/composite-shape.hpp"
#include "io-utils.hpp"
#include "shape-parser.hpp"

#include <exception>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

namespace ketov
{
  void safeAppend(ketov::CompositeShape &shapes, ketov::Shape *shape)
  {
    try
    {
      shapes.append(shape);
    }
    catch (...)
    {
      delete shape;
      throw;
    }
  }

  void processScale(std::istream &in, ketov::CompositeShape &shapes)
  {
    if (shapes.empty())
    {
      throw std::invalid_argument("Nothing to scale");
    }
    double x = 0.0;
    double y = 0.0;
    double factor = 0.0;
    if (!(in >> x >> y >> factor))
    {
      throw std::invalid_argument("Invalid scale parameters");
    }

    in >> std::ws;
    if (!in.eof())
    {
      throw std::invalid_argument("Unexpected characters after scale parameters");
    }

    if (factor <= 0.0)
    {
      throw std::invalid_argument("Scale factor must be positive");
    }

    std::ostringstream before;
    ketov::printShapesState(before, shapes);

    ketov::scaleComposite(shapes, {x, y}, factor);

    std::cout << before.str() << "\n";
    ketov::printShapesState(std::cout, shapes);
    std::cout << "\n";
  }
}

int main()
{
  ketov::CompositeShape shapes;
  bool has_shape_errors = false;
  bool is_scaled = false;

  std::string line;
  while (std::getline(std::cin, line))
  {
    std::istringstream iss(line);
    std::string command;
    if (!(iss >> command))
    {
      continue;
    }

    if (command == "SCALE")
    {
      try
      {
        ketov::processScale(iss, shapes);
      }
      catch (const std::exception &e)
      {
        std::cerr << e.what() << "\n";
        return 1;
      }
      is_scaled = true;
      break;
    }

    bool is_supported = false;
    ketov::Shape *shape = nullptr;
    try
    {
      shape = ketov::readShape(command, iss, is_supported);
      if (is_supported && shape != nullptr)
      {
        ketov::safeAppend(shapes, shape);
      }
    }
    catch (const std::exception &)
    {
      has_shape_errors = true;
    }
  }

  if (!is_scaled)
  {
    std::cerr << "SCALE command was not provided\n";
    return 1;
  }

  if (has_shape_errors)
  {
    std::cerr << "Some supported shapes had invalid description and were skipped\n";
  }

  return 0;
}
