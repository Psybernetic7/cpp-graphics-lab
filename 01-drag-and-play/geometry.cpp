#include "geometry.h"

namespace
{
float cross(sf::Vector2f u, sf::Vector2f v)
{
    return u.x * v.y - u.y * v.x;
}
}

bool isPointInTriangle(sf::Vector2f a, sf::Vector2f b, sf::Vector2f c, sf::Vector2f p)
{
    float d1 = cross(b - a, p - a);
    float d2 = cross(c - b, p - b);
    float d3 = cross(a - c, p - c);

    bool hasNegative = (d1 < 0) || (d2 < 0) || (d3 < 0);
    bool hasPositive = (d1 > 0) || (d2 > 0) || (d3 > 0);
    return !(hasNegative && hasPositive);
}