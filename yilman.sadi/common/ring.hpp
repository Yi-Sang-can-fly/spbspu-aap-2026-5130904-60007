#ifndef RING_HPP
#define RING_HPP
#include "base-types.hpp"
#include "shape.hpp"

namespace yilman {
  class Ring final: public Shape {
  public:
    Ring(const point_t &pos, double outer_radius, double inner_radius);
    Shape *clone() const override;
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t &pos) override;
    void move(double dx, double dy) override;
    void scale(double factor) override;

  private:
    point_t pos_;
    double outer_radius_;
    double inner_radius_;
  };
}

#endif
