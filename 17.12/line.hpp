#ifndef LINE_HPP
#define LINE_HPP

#include "base-types.hpp"

namespace davydkina
{
  struct Line: IDraw
  {
    Line(p_t first, p_t second);

    p_t begin() const override;
    p_t next(p_t curr) const override;
    const char* color() const override;

  private:
    p_t a;
    p_t b;
  };
}

#endif
