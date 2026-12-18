#include "array-utils.hpp"
#include <ostream>
#include <stdexcept>
#include "../common/shape-utils.hpp"

double yilman::getTotalArea(const Shape *const *shapes, std::size_t size)
{
  double total = 0.0;
  for (std::size_t i = 0; i < size; ++i) {
    total += shapes[i]->getArea();
  }
  return total;
}

yilman::rectangle_t yilman::getTotalFrameRect(const Shape *const *shapes, std::size_t size)
{
  if (size == 0) {
    throw std::invalid_argument("No shapes to calculate frame");
  }
  rectangle_t total = shapes[0]->getFrameRect();
  for (std::size_t i = 1; i < size; ++i) {
    total = uniteFrameRects(total, shapes[i]->getFrameRect());
  }
  return total;
}

void yilman::scaleShapes(Shape *const *shapes, std::size_t size, const point_t &center, double factor)
{
  if (factor <= 0.0) {
    throw std::invalid_argument("Scale factor must be positive");
  }
  for (std::size_t i = 0; i < size; ++i) {
    scaleShape(*shapes[i], center, factor);
  }
}

void yilman::printShapes(std::ostream &out, const Shape *const *shapes, std::size_t size)
{
  for (std::size_t i = 0; i < size; ++i) {
    printShape(out, *shapes[i], i + 1);
  }
  printTotal(out, getTotalArea(shapes, size), getTotalFrameRect(shapes, size));
}
