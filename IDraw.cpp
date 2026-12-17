#include <cstddef>
#include <cassert>
#include <stdexcept>

namespace voronova {
  struct p_t {
    int x, y;
  };

  bool operator==(p_t a, p_t b)
  {
    return (a.x == b.x) && (a.y == b.y);
  }

  bool operator!=(p_t a, p_t b)
  {
    return !(a == b);
  }

  struct IDraw {
    virtual p_t begin() const = 0;
    virtual p_t next(p_t curr) const = 0;
    virtual ~IDraw() = default;
  };

  template< class T >
  T* extend(const T* a, size_t sz, size_t d)
  {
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

  void points(const IDraw& shp, p_t** pts, size_t& sz)
  {
    size_t cap_res = 1;
    size_t sz_res = 0;
    p_t* res = new p_t[cap_res];
    try {
      const p_t first = shp.begin();
      res[sz_res++] = first;
      p_t curr = shp.next(first);
      while (curr != first) {
        if (sz_res == cap_res) {
          p_t* tmp = extend(res, sz_res, sz_res);
          delete [] res;
          res = tmp;
          cap_res *= 2;
        }
        res[sz_res++] = curr;
        curr = shp.next(curr);
      }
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
    p_t a_;
  };

  Pt::Pt(p_t t):
    a_{t}
  {}

  p_t Pt::begin() const
  {
    return a_;
  }

  p_t Pt::next(p_t) const
  {
    return a_;
  }

  struct HLine: IDraw {
    HLine(p_t start, int length);
    p_t begin() const override;
    p_t next(p_t curr) const override;
   private:
    p_t start_;
    int length_;
  };

  HLine::HLine(p_t start, int length):
    start_(start),
    length_(length)
  {
    if (length <= 0) {
      throw std::invalid_argument("length must be positive");
    }
  }

  p_t HLine::begin() const
  {
    return start_;
  }

  p_t HLine::next(p_t curr) const
  {
    if (curr.x == start_.x + length_ - 1) {
      return start_;
    }
    return p_t{curr.x + 1, curr.y};
  }
}



int main()
{
  using namespace voronova;

  IDraw* shp = new Pt(p_t{1, 2});
  p_t* dots[1] = {};
  size_t sz = 0;
  try {
    points(*shp, dots, sz);
  } catch (...) {
    delete shp;
    return 1;
  }
  assert(sz == 1 && "bad points extraction");
  assert((dots[0][0] == p_t{1, 2}) && "bad point inside");
  delete [] dots[0];
  delete shp;

  IDraw* line = new HLine(p_t{0, 0}, 3);
  p_t* lineDots[1] = {};
  size_t lineSz = 0;
  try {
    points(*line, lineDots, lineSz);
  } catch (...) {
    delete line;
    return 1;
  }
  assert(lineSz == 3 && "bad line points count");
  assert((lineDots[0][0] == p_t{0, 0}) && "bad first point");
  assert((lineDots[0][1] == p_t{1, 0}) && "bad second point");
  assert((lineDots[0][2] == p_t{2, 0}) && "bad third point");
  delete [] lineDots[0];
  delete line;
}

void draw(frame_t fr, char * cnv, const p_t* pts, size_t size) {
  for (size_t i = 0; i < rows(fr) * cols(fr); ++i) {
    cnv[i] = '.';
  }
}