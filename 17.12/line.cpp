#include "line.hpp"

davydkina::Line::Line(davydkina::p_t first, davydkina::p_t second):
  a{first},
  b{second}
{}

davydkina::p_t davydkina::Line::begin() const
{
  return a;
}

davydkina::p_t davydkina::Line::next(davydkina::p_t curr) const
{
  return curr == a ? b : a;
}

const char* davydkina::Line::color() const
{
  return "\033[95m";
}
