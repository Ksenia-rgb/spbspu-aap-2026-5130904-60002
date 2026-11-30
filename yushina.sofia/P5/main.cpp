int main()
{
  yushina::Shape *shapes[max_shapes] = {};
  int count = 0;

  try
  {
    shapes[count++] = new yushina::Ellipse(yushina::point_t{0.0, 0.0}, kEllipseRadX, kEllipseRadY);

    shapes[count++] = new yushina::Triangle(
        yushina::point_t{0.0, 0.0}, yushina::point_t{kTriangleX, 0.0}, yushina::point_t{0.0, kTriangleY});
  }
  catch (const std::bad_alloc &e)
  {
    std::cerr << "Error: memory allocation failed: " << e.what() << "\n";

    for (int i = 0; i < count; ++i)
    {
      delete shapes[i];
    }

    return 1;
  }

  std::cout << "Before Scaling:\n";
  printShapeInfo(shapes, count);

  yushina::point_t scale_center{};
  double k = 1.0;

  std::cout << "Enter scaling center (x y): ";

  if (!(std::cin >> scale_center.x >> scale_center.y))
  {
    std::cerr << "Error: invalid scaling center\n";

    for (int i = 0; i < count; ++i)
    {
      delete shapes[i];
    }

    return 1;
  }

  std::cout << "Enter scale coefficient (k > 0): ";

  if (!(std::cin >> k) || k <= 0.0)
  {
    std::cerr << "Error: invalid scale coefficient\n";

    for (int i = 0; i < count; ++i)
    {
      delete shapes[i];
    }

    return 1;
  }

  for (int i = 0; i < count; ++i)
  {
    const yushina::rectangle_t frame = shapes[i]->getFrameRect();

    const double dx = (k - 1.0) * (frame.pos.x - scale_center.x);
    const double dy = (k - 1.0) * (frame.pos.y - scale_center.y);

    shapes[i]->scale(k);
    shapes[i]->move(dx, dy);
  }

  std::cout << "\nAfter Scaling:\n";
  printShapeInfo(shapes, count);

  for (int i = 0; i < count; ++i)
  {
    delete shapes[i];
  }

  return 0;
}
