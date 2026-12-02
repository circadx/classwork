#include <cstddef>
#include <cassert>

namespace davydkina
{
  struct p_t { int x, y; };
  struct IDraw {
    virtual p_t begin() const = 0;
    virtual p_t next(p_t curr) const = 0;
    virtual ~IDraw() = default;
  };
  bool operator!=(p_t a, p_t b) {
    return a.x == b.x && a.y == b.y;
  }
  bool operator==(p_t a, p_t b) {
    return !(a == b);
  }
  template< class T >
  T* extend(const T* a, size_t sz, size_t d) {
    T* r = new T[sz + d];
    for (size_t i = 0; i < sz; ++i) {
      try {
        r[i] = a[i];
      } catch (...) {
        delete [] r;
        throw;
      }
    }
    return r;
  }

  void points(const IDraw& shp, p_t** pts, size_t& sz) {
    p_t first = shp.begin(), curr = first;
    size_t cap_res = 1, sz_res = 0;
    p_t* res = new p_t[cap_res];
    try {
      do {
        if (sz_res == cap_res) {
          p_t* tmp = extend(res, sz_res, cap_rez);
          delete [] res;
          res = tmp;
          cap_res *= 2;
        }
        res[sz_res++] = curr;
        curr = shp.next(curr);
      } while (curr != first);
    } catch (...) {
      delete [] res;
      throw;
    }
    sz = sz_res;
    *pts = res;
  }
  struct Pt: IDraw {
    explicit Pt(p_t t);
    p_t begin() const override;
    p_t next(p_t) const override;
  private:
    p_t a;
  };

  struct Line: IDraw {
    Line(p_t first, p_t second);
    p_t begin() const override;
    p_t next(p_t curr) const override;
  private:
    p_t a;
    p_t b;
  };

  Line::Line(p_t first, p_t second):
    a{first},
    b{second}
  {}

  p_t Line::begin() const {
    return a;
  }

  p_t Line::next(p_t curr) const {
    return curr == a ? b : a;
  }
}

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

int main() {
  davydkina::IDraw* shp = new davydkina::Pt(p_t{1, 2});
  davydkina::p_t* dots[1] = {};
  size_t sz = 0;
  try {
    davydkina::points(*shp, dots, sz);
  } catch (...) {
    delete shp;
    return 1;
  }
  assert(sz == 1 && "bad points extraction");
  assert((dots[0][0] == p_t{1, 2}) && "bad point inside");
  delete [] dots[0];
  delete shp;

  Line line(p_t{1, 2}, p_t{3, 4});
  p_t* dots = nullptr;
  size_t sz = 0;
  points(line, &dots, sz);
  assert(sz == 2);
  assert(dots[0] == p_t{1, 2});
  assert(dots[1] == p_t{3, 4});
  delete[] dots;
}
