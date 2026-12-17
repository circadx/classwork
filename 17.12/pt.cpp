#include "pt.hpp"

davydkina::Pt::Pt(davydkina::p_t t):
  a{t}
{}

davydkina::p_t davydkina::Pt::begin() const
{
  return a;
}

davydkina::p_t davydkina::Pt::next(davydkina::p_t) const
{
  return a;
}

const char* davydkina::Pt::color() const
{
  return "\033[92m";
}
