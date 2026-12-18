#include "ring.hpp"
#include <stdexcept>

namespace {
  constexpr double pi = 3.14159265358979323846;
}

yilman::Ring::Ring(const point_t &pos, double outer_radius, double inner_radius):
  pos_(pos),
  outer_radius_(outer_radius),
  inner_radius_(inner_radius)
{
  if (inner_radius <= 0.0 || outer_radius <= inner_radius) {
    throw std::invalid_argument("Ring radii must satisfy 0 < inner < outer");
  }
}

yilman::Shape *yilman::Ring::clone() const
{
  return new Ring(*this);
}

double yilman::Ring::getArea() const
{
  return pi * (outer_radius_ * outer_radius_ - inner_radius_ * inner_radius_);
}

yilman::rectangle_t yilman::Ring::getFrameRect() const
{
  const double diameter = 2.0 * outer_radius_;
  return {diameter, diameter, pos_};
}

void yilman::Ring::move(const point_t &pos)
{
  pos_ = pos;
}

void yilman::Ring::move(double dx, double dy)
{
  pos_.x += dx;
  pos_.y += dy;
}

void yilman::Ring::scale(double factor)
{
  if (factor <= 0.0) {
    throw std::invalid_argument("Scale factor must be positive");
  }
  outer_radius_ *= factor;
  inner_radius_ *= factor;
}
