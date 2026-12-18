#include "square.hpp"
#include <stdexcept>

yilman::Square::Square(const point_t &pos, double side):
  pos_(pos),
  side_(side)
{
  if (side <= 0.0) {
    throw std::invalid_argument("Square side must be positive");
  }
}

yilman::Shape *yilman::Square::clone() const
{
  return new Square(*this);
}

double yilman::Square::getArea() const
{
  return side_ * side_;
}

yilman::rectangle_t yilman::Square::getFrameRect() const
{
  return {side_, side_, pos_};
}

void yilman::Square::move(const point_t &pos)
{
  pos_ = pos;
}

void yilman::Square::move(double dx, double dy)
{
  pos_.x += dx;
  pos_.y += dy;
}

void yilman::Square::scale(double factor)
{
  if (factor <= 0.0) {
    throw std::invalid_argument("Scale factor must be positive");
  }
  side_ *= factor;
}
