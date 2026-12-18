#include "shape-utils.hpp"
#include <algorithm>
#include <ostream>

yilman::rectangle_t yilman::uniteFrameRects(const rectangle_t &first, const rectangle_t &second)
{
  const double left = std::min(first.pos.x - first.width / 2, second.pos.x - second.width / 2);
  const double right = std::max(first.pos.x + first.width / 2, second.pos.x + second.width / 2);
  const double bottom = std::min(first.pos.y - first.height / 2, second.pos.y - second.height / 2);
  const double top = std::max(first.pos.y + first.height / 2, second.pos.y + second.height / 2);
  return {right - left, top - bottom, {(left + right) / 2, (bottom + top) / 2}};
}

void yilman::scaleShape(Shape &shape, const point_t &center, double factor)
{
  const point_t before = shape.getFrameRect().pos;
  shape.move(center);
  const point_t after = shape.getFrameRect().pos;
  const double dx = (before.x - after.x) * factor;
  const double dy = (before.y - after.y) * factor;
  shape.scale(factor);
  shape.move(dx, dy);
}

void yilman::printFrameRect(std::ostream &out, const rectangle_t &frame)
{
  out << "center (" << frame.pos.x << ", " << frame.pos.y << "), ";
  out << "width " << frame.width << ", height " << frame.height << "\n";
}

void yilman::printShape(std::ostream &out, const Shape &shape, std::size_t number)
{
  out << "Shape " << number << " area: " << shape.getArea() << "\n";
  out << "Shape " << number << " frame: ";
  printFrameRect(out, shape.getFrameRect());
}

void yilman::printTotal(std::ostream &out, double area, const rectangle_t &frame)
{
  out << "Total area: " << area << "\n";
  out << "Total frame: ";
  printFrameRect(out, frame);
}
