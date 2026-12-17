#include <cassert>
#include <iostream>

#include "base-types.hpp"
#include "pt.hpp"
#include "line.hpp"

int main()
{
  davydkina::IDraw* shp =
    new davydkina::Pt(davydkina::p_t{1, 2});

  davydkina::p_t* dots = nullptr;
  size_t sz = 0;

  try
  {
    davydkina::points(*shp, &dots, sz);
  }
  catch (...)
  {
    delete shp;
    return 1;
  }

  assert(sz == 1 && "bad points extraction");
  assert((dots[0] == davydkina::p_t{1, 2}) &&
    "bad point inside");

  std::cout << shp->color();

  for (size_t i = 0; i < sz; ++i)
  {
    std::cout << "(" << dots[i].x << ", "
      << dots[i].y << ")\n";
  }

  std::cout << "\033[0m";

  delete [] dots;
  delete shp;

  davydkina::Line line(
    davydkina::p_t{1, 2},
    davydkina::p_t{3, 4}
  );

  davydkina::p_t* line_dots = nullptr;
  size_t line_sz = 0;

  davydkina::points(line, &line_dots, line_sz);

  assert(line_sz == 2);
  assert((line_dots[0] == davydkina::p_t{1, 2}));
  assert((line_dots[1] == davydkina::p_t{3, 4}));

  std::cout << line.color();

  for (size_t i = 0; i < line_sz; ++i)
  {
    std::cout << "(" << line_dots[i].x << ", "
      << line_dots[i].y << ")\n";
  }

  std::cout << "\033[0m";

  delete [] line_dots;

  return 0;
}
