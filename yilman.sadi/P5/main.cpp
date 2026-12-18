#include <cstddef>
#include <exception>
#include <iostream>
#include "../common/base-types.hpp"
#include "../common/rectangle.hpp"
#include "../common/ring.hpp"
#include "../common/shape.hpp"
#include "../common/square.hpp"
#include "array-utils.hpp"

int main()
{
  constexpr std::size_t size = 3;
  yilman::Shape *shapes[size] = {nullptr, nullptr, nullptr};
  int status = 0;
  try {
    shapes[0] = new yilman::Rectangle({0, 0}, 4, 2);
    shapes[1] = new yilman::Square({4, 4}, 2);
    shapes[2] = new yilman::Ring({-3, 4}, 2, 1);

    std::cout << "Before scaling:\n";
    yilman::printShapes(std::cout, shapes, size);

    yilman::point_t center = {0.0, 0.0};
    double factor = 0.0;
    std::cin >> center.x >> center.y >> factor;
    if (!std::cin) {
      std::cerr << "Error: expected point (x y) and scale factor\n";
      status = 1;
    } else if (factor <= 0.0) {
      std::cerr << "Error: scale factor must be positive\n";
      status = 1;
    } else {
      yilman::scaleShapes(shapes, size, center, factor);
      std::cout << "After scaling:\n";
      yilman::printShapes(std::cout, shapes, size);
    }
  } catch (const std::exception &e) {
    std::cerr << "Error: " << e.what() << "\n";
    status = 2;
  }

  for (std::size_t i = 0; i < size; ++i) {
    delete shapes[i];
  }
  return status;
}
