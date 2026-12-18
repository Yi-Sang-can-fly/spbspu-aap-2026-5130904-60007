#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP

#include <cstddef>

#include "../common/shape.hpp"

namespace devret
{
  class CompositeShape
  {
  public:
    CompositeShape();
    CompositeShape(const CompositeShape &other);
    CompositeShape(CompositeShape &&other) noexcept;
    CompositeShape &operator=(const CompositeShape &other);
    CompositeShape &operator=(CompositeShape &&other) noexcept;
    ~CompositeShape();

    void preappend(const Shape &shape);
    void append(const Shape &shape);
    void add(size_t index, const Shape &shape);

    Shape &first();
    const Shape &first() const;
    Shape &last();
    const Shape &last() const;
    Shape &at(size_t index);
    const Shape &at(size_t index) const;
    Shape &get(size_t index);
    const Shape &get(size_t index) const;

    bool remove(size_t index);
    bool dropFirst();
    bool dropLast();
    void clear() noexcept;

    size_t size() const noexcept;
    bool empty() const noexcept;
    void swap(CompositeShape &other) noexcept;

  private:
    Shape **shapes_;
    size_t size_;
  };
}

#endif
