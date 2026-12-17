#ifndef IDRAW_HPP
#define IDRAW_HPP

#include <cstddef>
#include "pod_point.hpp"

namespace voronova {
    struct IDraw {
        virtual p_t begin() const = 0;
        virtual p_t next(p_t curr) const = 0;
        virtual ~IDraw() = default;
    };

    void clear(IDraw** shps, std::size_t size);
    void points(
        const IDraw* const* shps,
        std::size_t sz_shps,
        p_t** pts,
        std::size_t& sz
    );
}

#endif