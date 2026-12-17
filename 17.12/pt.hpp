#ifndef PT_HPP
#define PT_HPP

#include "base-types.hpp"

namespace davydkina
{
  struct Pt: IDraw
  {
    explicit Pt(p_t t);

    p_t begin() const override;
    p_t next(p_t curr) const override;
    const char* color() const override;

  private:
    p_t a;
  };
}

#endif
