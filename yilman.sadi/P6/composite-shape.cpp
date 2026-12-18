#include "composite-shape.hpp"
#include <stdexcept>
#include <utility>

yilman::CompositeShape::CompositeShape() noexcept:
  shapes_(nullptr),
  size_(0)
{}

yilman::CompositeShape::CompositeShape(const CompositeShape &other):
  CompositeShape()
{
  if (!other.empty()) {
    shapes_ = new Shape *[other.size_];
    for (std::size_t i = 0; i < other.size_; ++i) {
      shapes_[i] = other.shapes_[i]->clone();
      ++size_;
    }
  }
}

yilman::CompositeShape::CompositeShape(CompositeShape &&other) noexcept:
  CompositeShape()
{
  swap(other);
}

yilman::CompositeShape::~CompositeShape()
{
  clear();
}

yilman::CompositeShape &yilman::CompositeShape::operator=(const CompositeShape &other)
{
  CompositeShape copy(other);
  swap(copy);
  return *this;
}

yilman::CompositeShape &yilman::CompositeShape::operator=(CompositeShape &&other) noexcept
{
  CompositeShape moved(std::move(other));
  swap(moved);
  return *this;
}

void yilman::CompositeShape::preappend(const Shape &shape)
{
  add(0, shape);
}

void yilman::CompositeShape::append(const Shape &shape)
{
  add(size_, shape);
}

void yilman::CompositeShape::add(std::size_t index, const Shape &shape)
{
  if (index > size_) {
    throw std::out_of_range("Position for new shape is out of range");
  }
  Shape **const extended = new Shape *[size_ + 1];
  try {
    extended[index] = shape.clone();
  } catch (...) {
    delete[] extended;
    throw;
  }
  for (std::size_t i = 0; i < index; ++i) {
    extended[i] = shapes_[i];
  }
  for (std::size_t i = index; i < size_; ++i) {
    extended[i + 1] = shapes_[i];
  }
  delete[] shapes_;
  shapes_ = extended;
  ++size_;
}

yilman::Shape &yilman::CompositeShape::first()
{
  return at(0);
}

const yilman::Shape &yilman::CompositeShape::first() const
{
  return at(0);
}

yilman::Shape &yilman::CompositeShape::last()
{
  return at(size_ - 1);
}

const yilman::Shape &yilman::CompositeShape::last() const
{
  return at(size_ - 1);
}

yilman::Shape &yilman::CompositeShape::at(std::size_t index)
{
  return const_cast< Shape & >(static_cast< const CompositeShape & >(*this).at(index));
}

const yilman::Shape &yilman::CompositeShape::at(std::size_t index) const
{
  if (index >= size_) {
    throw std::out_of_range("Shape index is out of range");
  }
  return *shapes_[index];
}

yilman::Shape &yilman::CompositeShape::get(std::size_t index) noexcept
{
  return const_cast< Shape & >(static_cast< const CompositeShape & >(*this).get(index));
}

const yilman::Shape &yilman::CompositeShape::get(std::size_t index) const noexcept
{
  return *shapes_[index];
}

void yilman::CompositeShape::remove(std::size_t index)
{
  if (index >= size_) {
    throw std::out_of_range("Shape index is out of range");
  }
  delete shapes_[index];
  for (std::size_t i = index + 1; i < size_; ++i) {
    shapes_[i - 1] = shapes_[i];
  }
  --size_;
}

void yilman::CompositeShape::dropFirst()
{
  remove(0);
}

void yilman::CompositeShape::dropLast()
{
  remove(size_ - 1);
}

void yilman::CompositeShape::clear() noexcept
{
  for (std::size_t i = 0; i < size_; ++i) {
    delete shapes_[i];
  }
  delete[] shapes_;
  shapes_ = nullptr;
  size_ = 0;
}

std::size_t yilman::CompositeShape::size() const noexcept
{
  return size_;
}

bool yilman::CompositeShape::empty() const noexcept
{
  return size_ == 0;
}

void yilman::CompositeShape::swap(CompositeShape &other) noexcept
{
  std::swap(shapes_, other.shapes_);
  std::swap(size_, other.size_);
}
