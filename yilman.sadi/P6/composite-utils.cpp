#include "composite-utils.hpp"
#include <cstddef>
#include <ostream>
#include <stdexcept>
#include "../common/shape-utils.hpp"

double yilman::getTotalArea(const CompositeShape &composite)
{
  double total = 0.0;
  for (std::size_t i = 0; i < composite.size(); ++i) {
    total += composite.get(i).getArea();
  }
  return total;
}

yilman::rectangle_t yilman::getTotalFrameRect(const CompositeShape &composite)
{
  rectangle_t total = composite.first().getFrameRect();
  for (std::size_t i = 1; i < composite.size(); ++i) {
    total = uniteFrameRects(total, composite.get(i).getFrameRect());
  }
  return total;
}

void yilman::scaleShapes(CompositeShape &composite, const point_t &center, double factor)
{
  if (factor <= 0.0) {
    throw std::invalid_argument("Scale factor must be positive");
  }
  for (std::size_t i = 0; i < composite.size(); ++i) {
    scaleShape(composite.get(i), center, factor);
  }
}

void yilman::printShapes(std::ostream &out, const CompositeShape &composite)
{
  for (std::size_t i = 0; i < composite.size(); ++i) {
    printShape(out, composite.get(i), i + 1);
  }
  printTotal(out, getTotalArea(composite), getTotalFrameRect(composite));
}
