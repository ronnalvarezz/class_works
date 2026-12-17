#ifndef POD_POINT_HPP
#define POD_POINT_HPP

namespace voronova {
    struct p_t {
        int x, y;
        char glyph;
    };

    bool operator!=(p_t a, p_t b);
    bool operator==(p_t a, p_t b);
}

#endif