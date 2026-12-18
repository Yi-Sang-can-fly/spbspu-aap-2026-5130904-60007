#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <utility>

#include "../common/base-types.hpp"
#include "../common/rectangle.hpp"
#include "../common/ring.hpp"
#include "../common/shape-utils.hpp"
#include "../common/square.hpp"

#include "composite-shape.hpp"

namespace devret
{
  void printComposite(const CompositeShape &composite)
  {
    const Shape **const view = new const Shape *[composite.size()];
    for (size_t i = 0; i < composite.size(); ++i)
    {
      view[i] = &composite.get(i);
    }
    printShapes(view, composite.size());
    delete[] view;
  }

  void scaleComposite(CompositeShape &composite, const point_t &center, double factor)
  {
    for (size_t i = 0; i < composite.size(); ++i)
    {
      scaleAbout(composite.get(i), center, factor);
    }
  }
}

int main()
{
  const devret::point_t rect_pos = {0.0, 0.0};
  const double rect_width = 4.0;
  const double rect_height = 3.0;
  const devret::point_t square_pos = {5.0, 5.0};
  const double square_side = 2.0;
  const devret::point_t ring_pos = {-3.0, 2.0};
  const double ring_outer = 3.0;
  const double ring_inner = 1.0;
  const size_t missing_index = 10;

  try
  {
    devret::point_t center = {0.0, 0.0};
    double factor = 0.0;
    std::cout << "Enter scaling center (x y) and scale factor: ";
    devret::readScaling(std::cin, center, factor);

    const devret::Rectangle rectangle(rect_pos, rect_width, rect_height);
    const devret::Square square(square_pos, square_side);
    const devret::Ring ring(ring_pos, ring_outer, ring_inner);

    devret::CompositeShape composite;
    composite.append(rectangle);
    composite.preappend(ring);
    composite.add(1, square);
    std::cout << "Composite has " << composite.size() << " shapes\n";
    std::cout << "First area: " << composite.first().getArea();
    std::cout << ", last area: " << composite.last().getArea() << "\n";

    try
    {
      composite.at(composite.size());
    }
    catch (const std::out_of_range &error)
    {
      std::cout << "at() failed: " << error.what() << "\n";
    }

    devret::CompositeShape copy(composite);
    copy.dropFirst();
    devret::CompositeShape moved;
    moved = std::move(copy);
    std::cout << "Copy has " << moved.size() << " shapes, moved-from composite is ";
    std::cout << (copy.empty() ? "empty" : "not empty") << "\n";

    std::cout << "Before scaling:\n";
    devret::printComposite(composite);
    devret::scaleComposite(composite, center, factor);
    std::cout << "After scaling:\n";
    devret::printComposite(composite);
    std::cout << "Copy is independent and unchanged:\n";
    devret::printComposite(moved);

    std::cout << "remove(" << missing_index << "): ";
    std::cout << (moved.remove(missing_index) ? "removed" : "no such shape") << "\n";
    moved.dropLast();
    moved.clear();
    std::cout << "Cleared copy is " << (moved.empty() ? "empty" : "not empty") << "\n";
  }
  catch (const std::exception &error)
  {
    std::cerr << "Error: " << error.what() << "\n";
    return 1;
  }
  return 0;
}
