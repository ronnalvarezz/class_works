#ifndef POD_FRAME_HPP
#define POD_FRAME_HPP

#include <cstddef>
#include <iosfwd>
#include "pod_point.hpp"

namespace voronova {
    struct frame_t {
        p_t aa, bb;
    };

    std::size_t cols(frame_t fr);
    std::size_t rows(frame_t fr);

    frame_t frame(const p_t* pts, std::size_t size);
    char* canvas(frame_t fr);
    void draw(frame_t fr, char* cnv, const p_t* pts, std::size_t size);
    void out(std::ostream& os, frame_t fr, const char* chs);
}

#endif