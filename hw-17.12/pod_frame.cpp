#include "pod_frame.hpp"

#include <algorithm>
#include <cassert>
#include <iostream>

voronova::frame_t voronova::frame(
    const voronova::p_t* pts,
    std::size_t sz
)
{
    assert(sz > 0 && "sz should be at least 1");

    int minx = pts[0].x;
    int maxx = minx;
    int miny = pts[0].y;
    int maxy = miny;

    for (std::size_t i = 1; i < sz; ++i) {
        const int x = pts[i].x;
        const int y = pts[i].y;

        minx = std::min(minx, x);
        maxx = std::max(maxx, x);
        miny = std::min(miny, y);
        maxy = std::max(maxy, y);
    }

    return {{minx, miny, '\0'}, {maxx, maxy, '\0'}};
}

std::size_t voronova::cols(voronova::frame_t fr)
{
    return static_cast<std::size_t>(fr.bb.x - fr.aa.x + 1);
}

std::size_t voronova::rows(voronova::frame_t fr)
{
    return static_cast<std::size_t>(fr.bb.y - fr.aa.y + 1);
}

char* voronova::canvas(voronova::frame_t fr)
{
    return new char[cols(fr) * rows(fr)];
}

void voronova::out(
    std::ostream& os,
    voronova::frame_t fr,
    const char* chs
)
{
    for (std::size_t i = 0; i < rows(fr); ++i) {
        for (std::size_t j = 0; j < cols(fr); ++j) {
            os << chs[i * cols(fr) + j];
        }
        os << '\n';
    }
}

void voronova::draw(
    voronova::frame_t fr,
    char* cnv,
    const voronova::p_t* pts,
    std::size_t size
)
{
    const std::size_t r = rows(fr);
    const std::size_t c = cols(fr);

    for (std::size_t i = 0; i < r * c; ++i) {
        cnv[i] = '.';
    }

    for (std::size_t i = 0; i < size; ++i) {
        const int x = pts[i].x;
        const int y = pts[i].y;

        assert(fr.aa.x <= x && x <= fr.bb.x);
        assert(fr.aa.y <= y && y <= fr.bb.y);

        const std::size_t dx = static_cast<std::size_t>(x - fr.aa.x);
        const std::size_t dy = static_cast<std::size_t>(fr.bb.y - y);
        cnv[dy * c + dx] = pts[i].glyph ? pts[i].glyph : '*';
    }
}