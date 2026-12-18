#ifndef ARRAY_UTILS_HPP
#define ARRAY_UTILS_HPP
#include <cstddef>
#include <iosfwd>
#include "../common/base-types.hpp"
#include "../common/shape.hpp"

namespace yilman {
  double getTotalArea(const Shape *const *shapes, std::size_t size);
  rectangle_t getTotalFrameRect(const Shape *const *shapes, std::size_t size);
  void scaleShapes(Shape *const *shapes, std::size_t size, const point_t &center, double factor);
  void printShapes(std::ostream &out, const Shape *const *shapes, std::size_t size);
}

#endif
