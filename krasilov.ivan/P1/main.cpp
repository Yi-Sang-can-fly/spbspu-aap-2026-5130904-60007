#include <cstddef>
#include <iostream>
#include <limits>
#include <stdexcept>

namespace
{
  const int end_marker{0};
}

struct ISeqProperty
{
  std::size_t operator()() const
  {
    return result();
  }

  void operator()(int i)
  {
    next(i);
  }

  virtual ~ISeqProperty() = default;

private:
  virtual std::size_t result() const = 0;
  virtual void next(int i) = 0;
};

class IncSeqCounter: public ISeqProperty
{
public:
  IncSeqCounter():
    count_{0},
    prev_{end_marker},
    has_prev_{false}
  {}

private:
  std::size_t count_;
  int prev_;
  bool has_prev_;

  std::size_t result() const override
  {
    return count_;
  }

  void next(int i) override
  {
    if (has_prev_ && i > prev_)
    {
      if (count_ == std::numeric_limits<std::size_t>::max())
      {
        throw std::overflow_error("INC-SEQ counter overflow");
      }
      ++count_;
    }
    prev_ = i;
    has_prev_ = true;
  }
};

int main()
{
  IncSeqCounter counter;
  ISeqProperty& inc_seq{counter};

  try
  {
    int value{end_marker};
    while (std::cin >> value)
    {
      if (value == end_marker)
      {
        std::cout << inc_seq() << "\n";
        return 0;
      }
      inc_seq(value);
    }
  }
  catch (const std::exception& e)
  {
    std::cerr << e.what() << "\n";
    return 2;
  }

  std::cerr << "Invalid input sequence\n";
  return 1;
}
