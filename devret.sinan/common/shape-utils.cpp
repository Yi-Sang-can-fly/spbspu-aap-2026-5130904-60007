#include "shape-utils.hpp"

#include <algorithm>
#include <iostream>
#include <stdexcept>

namespace devret
{
  rectangle_t getTotalFrame(const Shape *const *shapes, size_t count)
  {
    if (count == 0)
    {
      throw std::invalid_argument("no shapes to build a frame for");
    }
    const rectangle_t first = shapes[0]->getFrameRect();
    double left = first.pos.x - first.width / 2;
    double right = first.pos.x + first.width / 2;
    double bottom = first.pos.y - first.height / 2;
    double top = first.pos.y + first.height / 2;
    for (size_t i = 1; i < count; ++i)
    {
      const rectangle_t frame = shapes[i]->getFrameRect();
      left = std::min(left, frame.pos.x - frame.width / 2);
      right = std::max(right, frame.pos.x + frame.width / 2);
      bottom = std::min(bottom, frame.pos.y - frame.height / 2);
      top = std::max(top, frame.pos.y + frame.height / 2);
    }
    return {right - left, top - bottom, {(left + right) / 2, (bottom + top) / 2}};
  }

  void printFrame(const rectangle_t &frame)
  {
    std::cout << "frame: center (" << frame.pos.x << ", " << frame.pos.y << "), ";
    std::cout << "width " << frame.width << ", height " << frame.height << "\n";
  }

  void printShapes(const Shape *const *shapes, size_t count)
  {
    double total_area = 0;
    for (size_t i = 0; i < count; ++i)
    {
      const double area = shapes[i]->getArea();
      total_area += area;
      std::cout << "shape " << i + 1 << ": area " << area << ", ";
      printFrame(shapes[i]->getFrameRect());
    }
    std::cout << "total area: " << total_area << "\n";
    if (count > 0)
    {
      std::cout << "total ";
      printFrame(getTotalFrame(shapes, count));
    }
  }

  void scaleAbout(Shape &shape, const point_t &center, double factor)
  {
    if (!(factor > 0))
    {
      throw std::invalid_argument("scale factor must be positive");
    }
    const point_t origin = shape.getFrameRect().pos;
    shape.move(center);
    shape.scale(factor);
    shape.move((origin.x - center.x) * factor, (origin.y - center.y) * factor);
  }

  void readScaling(std::istream &in, point_t &center, double &factor)
  {
    if (!(in >> center.x >> center.y >> factor))
    {
      throw std::invalid_argument("invalid scaling parameters");
    }
    if (!(factor > 0))
    {
      throw std::invalid_argument("scale factor must be positive");
    }
  }
}
