#ifndef COMPOSITE_UTILS_HPP
#define COMPOSITE_UTILS_HPP
#include <iosfwd>
#include "../common/base-types.hpp"
#include "composite-shape.hpp"

namespace yilman {
  double getTotalArea(const CompositeShape &composite);
  rectangle_t getTotalFrameRect(const CompositeShape &composite);
  void scaleShapes(CompositeShape &composite, const point_t &center, double factor);
  void printShapes(std::ostream &out, const CompositeShape &composite);
}

#endif
