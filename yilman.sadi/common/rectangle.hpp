#ifndef RECTANGLE_HPP
#define RECTANGLE_HPP
#include "base-types.hpp"
#include "shape.hpp"

namespace yilman {
  class Rectangle final: public Shape {
  public:
    Rectangle(const point_t &pos, double width, double height);
    Shape *clone() const override;
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t &pos) override;
    void move(double dx, double dy) override;
    void scale(double factor) override;

  private:
    point_t pos_;
    double width_;
    double height_;
  };
}

#endif
