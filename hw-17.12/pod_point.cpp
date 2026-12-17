#include "pod_point.hpp"

bool voronova::operator==(voronova::p_t a, voronova::p_t b)
{
    return a.x == b.x && a.y == b.y;
}

bool voronova::operator!=(voronova::p_t a, voronova::p_t b)
{
    return !(a == b);
}