#ifndef IDRAW_PT_HPP
#define IDRAW_PT_HPP

#include "pod_point.hpp"
#include "idraw.hpp"

namespace voronova {
    struct Pt : IDraw {
        explicit Pt(p_t t, char glyph = '*');

        p_t begin() const override;
        p_t next(p_t curr) const override;

    private:
        p_t a;
    };
}

#endif