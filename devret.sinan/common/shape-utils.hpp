#ifndef SHAPE_UTILS_HPP
#define SHAPE_UTILS_HPP

#include <cstddef>
#include <istream>

#include "base-types.hpp"
#include "shape.hpp"

namespace devret
{
  rectangle_t getTotalFrame(const Shape *const *shapes, size_t count);
  void printFrame(const rectangle_t &frame);
  void printShapes(const Shape *const *shapes, size_t count);
  void scaleAbout(Shape &shape, const point_t &center, double factor);
  void readScaling(std::istream &in, point_t &center, double &factor);
}

#endif
