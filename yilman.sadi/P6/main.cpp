#include <exception>
#include <iostream>
#include "../common/base-types.hpp"
#include "../common/rectangle.hpp"
#include "../common/ring.hpp"
#include "../common/square.hpp"
#include "composite-shape.hpp"
#include "composite-utils.hpp"

int main()
{
  try {
    yilman::CompositeShape composite;
    composite.append(yilman::Square({4, 4}, 2));
    composite.append(yilman::Ring({-3, 4}, 2, 1));
    composite.preappend(yilman::Rectangle({0, 0}, 4, 2));
    composite.add(1, yilman::Square({2, -3}, 1));

    std::cout << "Before scaling:\n";
    yilman::printShapes(std::cout, composite);

    yilman::point_t center = {0.0, 0.0};
    double factor = 0.0;
    std::cin >> center.x >> center.y >> factor;
    if (!std::cin) {
      std::cerr << "Error: expected point (x y) and scale factor\n";
      return 1;
    }
    if (factor <= 0.0) {
      std::cerr << "Error: scale factor must be positive\n";
      return 1;
    }

    yilman::scaleShapes(composite, center, factor);
    std::cout << "After scaling:\n";
    yilman::printShapes(std::cout, composite);
  } catch (const std::exception &e) {
    std::cerr << "Error: " << e.what() << "\n";
    return 2;
  }
  return 0;
}
