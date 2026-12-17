#include "idraw.hpp"

template<class T>
T* extend(const T* a, std::size_t sz, std::size_t d)
{
    T* r = new T[sz + d];

    try {
        for (std::size_t i = 0; i < sz; ++i) {
            r[i] = a[i];
        }
    } catch (...) {
        delete[] r;
        throw;
    }

    return r;
}

void voronova::clear(voronova::IDraw** shps, std::size_t size)
{
    for (std::size_t i = 0; i < size; ++i) {
        delete shps[i];
    }
}

static void points(
    const voronova::IDraw& shp,
    voronova::p_t** pts,
    std::size_t& sz,
    std::size_t& cap
)
{
    using voronova::p_t;

    std::size_t cap_res = (*pts == nullptr) ? 1 : cap;
    std::size_t sz_res = (*pts == nullptr) ? 0 : sz;
    p_t* res = (*pts == nullptr) ? new p_t[cap_res] : *pts;

    p_t first = shp.begin();
    const p_t start = first;

    do {
        if (sz_res == cap_res) {
            try {
                p_t* tmp = extend(res, sz_res, sz_res);
                delete[] res;
                res = tmp;
                cap_res *= 2;
            } catch (...) {
                *pts = res;
                sz = sz_res;
                cap = cap_res;
                throw;
            }
        }

        res[sz_res++] = first;
        first = shp.next(first);
    } while (first != start);

    sz = sz_res;
    cap = cap_res;
    *pts = res;
}

void voronova::points(
    const voronova::IDraw* const* shps,
    std::size_t sz_shps,
    voronova::p_t** pts,
    std::size_t& sz
)
{
    std::size_t cap = 0;

    for (std::size_t i = 0; i < sz_shps; ++i) {
        ::points(*shps[i], pts, sz, cap);
    }
}