#ifndef SHAPE_UTILS_HPP
#define SHAPE_UTILS_HPP
#include <cstddef>
#include <iosfwd>
#include "base-types.hpp"
#include "shape.hpp"

namespace yilman {
  rectangle_t uniteFrameRects(const rectangle_t &first, const rectangle_t &second);
  void scaleShape(Shape &shape, const point_t &center, double factor);
  void printFrameRect(std::ostream &out, const rectangle_t &frame);
  void printShape(std::ostream &out, const Shape &shape, std::size_t number);
  void printTotal(std::ostream &out, double area, const rectangle_t &frame);
}

#endif
