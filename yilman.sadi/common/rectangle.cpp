#include "rectangle.hpp"
#include <stdexcept>

yilman::Rectangle::Rectangle(const point_t &pos, double width, double height):
  pos_(pos),
  width_(width),
  height_(height)
{
  if (width <= 0.0 || height <= 0.0) {
    throw std::invalid_argument("Rectangle sides must be positive");
  }
}

yilman::Shape *yilman::Rectangle::clone() const
{
  return new Rectangle(*this);
}

double yilman::Rectangle::getArea() const
{
  return width_ * height_;
}

yilman::rectangle_t yilman::Rectangle::getFrameRect() const
{
  return {width_, height_, pos_};
}

void yilman::Rectangle::move(const point_t &pos)
{
  pos_ = pos;
}

void yilman::Rectangle::move(double dx, double dy)
{
  pos_.x += dx;
  pos_.y += dy;
}

void yilman::Rectangle::scale(double factor)
{
  if (factor <= 0.0) {
    throw std::invalid_argument("Scale factor must be positive");
  }
  width_ *= factor;
  height_ *= factor;
}
