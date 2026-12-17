#include <cassert>
#include <cstddef>
#include <iostream>
#include "paint.hpp"

int main()
{
    using voronova::IDraw;
    using voronova::Pt;
    using voronova::p_t;
    using voronova::frame_t;
    using voronova::points;
    using voronova::frame;
    using voronova::canvas;
    using voronova::draw;
    using voronova::out;
    using voronova::clear;

    int ret = 0;
    constexpr std::size_t SIZE = 3;

    IDraw* shps[SIZE] = {};
    p_t* dots[1] = {};
    char* cnv = nullptr;

    try {
        shps[0] = new Pt(p_t{1, 2, '\0'}, 'A');
        shps[1] = new Pt(p_t{6, 7, '\0'}, 'B');
        shps[2] = new Pt(p_t{-2, -4, '\0'}, 'C');

        std::size_t sz = 0;
        points(shps, SIZE, dots, sz);

        assert(sz == 3 && "bad points extraction");
        assert((dots[0][0] == p_t{1, 2, '\0'}) && "bad point inside");

        frame_t fr = frame(dots[0], sz);
        cnv = canvas(fr);
        draw(fr, cnv, dots[0], sz);
        out(std::cout, fr, cnv);
    } catch (...) {
        ret = 1;
    }

    delete[] dots[0];
    clear(shps, SIZE);
    delete[] cnv;

    return ret;
}