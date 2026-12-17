#ifndef BASE_TYPES_HPP
#define BASE_TYPES_HPP

#include <cstddef>

namespace davydkina
{
  struct p_t
  {
    int x, y;
  };

  struct IDraw
  {
    virtual p_t begin() const = 0;
    virtual p_t next(p_t curr) const = 0;
    virtual const char* color() const = 0;
    virtual ~IDraw() = default;
  };

  inline bool operator==(p_t a, p_t b)
  {
    return a.x == b.x && a.y == b.y;
  }

  inline bool operator!=(p_t a, p_t b)
  {
    return !(a == b);
  }

  template< class T >
  T* extend(const T* a, size_t sz, size_t d)
  {
    T* r = new T[sz + d];

    for (size_t i = 0; i < sz; ++i)
    {
      try
      {
        r[i] = a[i];
      }
      catch (...)
      {
        delete [] r;
        throw;
      }
    }

    return r;
  }

  inline void points(const IDraw& shp, p_t** pts, size_t& sz)
  {
    p_t first = shp.begin(), curr = first;
    size_t cap_res = 1, sz_res = 0;
    p_t* res = new p_t[cap_res];

    try
    {
      do
      {
        if (sz_res == cap_res)
        {
          p_t* tmp = extend(res, sz_res, cap_res);
          delete [] res;
          res = tmp;
          cap_res *= 2;
        }

        res[sz_res++] = curr;
        curr = shp.next(curr);

      } while (curr != first);
    }
    catch (...)
    {
      delete [] res;
      throw;
    }

    sz = sz_res;
    *pts = res;
  }
}

#endif
