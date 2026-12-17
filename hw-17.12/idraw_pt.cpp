#include "idraw_pt.hpp"

voronova::Pt::Pt(voronova::p_t t, char glyph)
    : a{t.x, t.y, glyph}
{}

voronova::p_t voronova::Pt::begin() const
{
    return a;
}

voronova::p_t voronova::Pt::next(voronova::p_t) const
{
    return a;
}