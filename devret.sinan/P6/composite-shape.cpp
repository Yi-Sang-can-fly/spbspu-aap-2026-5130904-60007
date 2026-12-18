#include "composite-shape.hpp"

#include <stdexcept>
#include <utility>

namespace devret
{
  namespace
  {
    Shape **allocate(size_t count)
    {
      if (count == 0)
      {
        return nullptr;
      }
      return new Shape *[count];
    }

    void destroy(Shape *const *shapes, size_t count) noexcept
    {
      for (size_t i = 0; i < count; ++i)
      {
        delete shapes[i];
      }
      delete[] shapes;
    }
  }

  CompositeShape::CompositeShape():
    shapes_(nullptr),
    size_(0)
  {}

  CompositeShape::CompositeShape(const CompositeShape &other):
    shapes_(nullptr),
    size_(0)
  {
    Shape **const copy = allocate(other.size_);
    size_t created = 0;
    try
    {
      while (created < other.size_)
      {
        copy[created] = other.shapes_[created]->clone();
        ++created;
      }
    }
    catch (...)
    {
      destroy(copy, created);
      throw;
    }
    shapes_ = copy;
    size_ = other.size_;
  }

  CompositeShape::CompositeShape(CompositeShape &&other) noexcept:
    shapes_(other.shapes_),
    size_(other.size_)
  {
    other.shapes_ = nullptr;
    other.size_ = 0;
  }

  CompositeShape &CompositeShape::operator=(const CompositeShape &other)
  {
    CompositeShape copy(other);
    swap(copy);
    return *this;
  }

  CompositeShape &CompositeShape::operator=(CompositeShape &&other) noexcept
  {
    if (this != &other)
    {
      clear();
      swap(other);
    }
    return *this;
  }

  CompositeShape::~CompositeShape()
  {
    clear();
  }

  void CompositeShape::preappend(const Shape &shape)
  {
    add(0, shape);
  }

  void CompositeShape::append(const Shape &shape)
  {
    add(size_, shape);
  }

  void CompositeShape::add(size_t index, const Shape &shape)
  {
    if (index > size_)
    {
      throw std::out_of_range("shape index is out of range");
    }
    Shape **const bigger = allocate(size_ + 1);
    Shape *copy = nullptr;
    try
    {
      copy = shape.clone();
    }
    catch (...)
    {
      delete[] bigger;
      throw;
    }
    for (size_t i = 0; i < index; ++i)
    {
      bigger[i] = shapes_[i];
    }
    bigger[index] = copy;
    for (size_t i = index; i < size_; ++i)
    {
      bigger[i + 1] = shapes_[i];
    }
    delete[] shapes_;
    shapes_ = bigger;
    ++size_;
  }

  Shape &CompositeShape::first()
  {
    return *shapes_[0];
  }

  const Shape &CompositeShape::first() const
  {
    return *shapes_[0];
  }

  Shape &CompositeShape::last()
  {
    return *shapes_[size_ - 1];
  }

  const Shape &CompositeShape::last() const
  {
    return *shapes_[size_ - 1];
  }

  Shape &CompositeShape::at(size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range("shape index is out of range");
    }
    return *shapes_[index];
  }

  const Shape &CompositeShape::at(size_t index) const
  {
    if (index >= size_)
    {
      throw std::out_of_range("shape index is out of range");
    }
    return *shapes_[index];
  }

  Shape &CompositeShape::get(size_t index)
  {
    return *shapes_[index];
  }

  const Shape &CompositeShape::get(size_t index) const
  {
    return *shapes_[index];
  }

  bool CompositeShape::remove(size_t index)
  {
    if (index >= size_)
    {
      return false;
    }
    Shape **const smaller = allocate(size_ - 1);
    for (size_t i = 0; i < index; ++i)
    {
      smaller[i] = shapes_[i];
    }
    for (size_t i = index + 1; i < size_; ++i)
    {
      smaller[i - 1] = shapes_[i];
    }
    delete shapes_[index];
    delete[] shapes_;
    shapes_ = smaller;
    --size_;
    return true;
  }

  bool CompositeShape::dropFirst()
  {
    return remove(0);
  }

  bool CompositeShape::dropLast()
  {
    return !empty() && remove(size_ - 1);
  }

  void CompositeShape::clear() noexcept
  {
    destroy(shapes_, size_);
    shapes_ = nullptr;
    size_ = 0;
  }

  size_t CompositeShape::size() const noexcept
  {
    return size_;
  }

  bool CompositeShape::empty() const noexcept
  {
    return size_ == 0;
  }

  void CompositeShape::swap(CompositeShape &other) noexcept
  {
    std::swap(shapes_, other.shapes_);
    std::swap(size_, other.size_);
  }
}
