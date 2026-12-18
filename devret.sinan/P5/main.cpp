#include <cstddef>
#include <iostream>
#include <stdexcept>

#include "../common/base-types.hpp"
#include "../common/rectangle.hpp"
#include "../common/ring.hpp"
#include "../common/shape-utils.hpp"
#include "../common/shape.hpp"
#include "../common/square.hpp"

int main()
{
  const size_t shape_count = 3;
  const devret::point_t rect_pos = {0.0, 0.0};
  const double rect_width = 4.0;
  const double rect_height = 3.0;
  const devret::point_t square_pos = {5.0, 5.0};
  const double square_side = 2.0;
  const devret::point_t ring_pos = {-3.0, 2.0};
  const double ring_outer = 3.0;
  const double ring_inner = 1.0;

  try
  {
    devret::point_t center = {0.0, 0.0};
    double factor = 0.0;
    std::cout << "Enter scaling center (x y) and scale factor: ";
    devret::readScaling(std::cin, center, factor);

    devret::Rectangle rectangle(rect_pos, rect_width, rect_height);
    devret::Square square(square_pos, square_side);
    devret::Ring ring(ring_pos, ring_outer, ring_inner);
    devret::Shape *const shapes[shape_count] = {&rectangle, &square, &ring};

    std::cout << "Before scaling:\n";
    devret::printShapes(shapes, shape_count);
    for (size_t i = 0; i < shape_count; ++i)
    {
      devret::scaleAbout(*shapes[i], center, factor);
    }
    std::cout << "After scaling:\n";
    devret::printShapes(shapes, shape_count);
  }
  catch (const std::exception &error)
  {
    std::cerr << "Error: " << error.what() << "\n";
    return 1;
  }
  return 0;
}
