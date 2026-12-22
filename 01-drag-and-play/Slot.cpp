#include "Slot.h"
#include "ShapeKind.h"

namespace {
    constexpr float snapDistance = 40.f;
}

//constructor
Slot::Slot(sf::Vector2f centre, sf::ConvexShape shape, ShapeKind kind)
    : m_centre(centre), m_shape(shape), m_kind(kind)
{
    m_shape.setPosition(m_centre);
}

void Slot::draw(sf::RenderTarget& target) const
{
    target.draw(m_shape);
}

sf::Vector2f Slot::centre() const {
    return m_centre;
}

bool Slot::isCloseToSnap(sf::Vector2f point) const {
    float dx = point.x - m_centre.x;
    float dy = point.y - m_centre.y;
    return dx*dx + dy*dy <= snapDistance*snapDistance;
}

bool Slot::isFilled() const {
    return m_isFilled;
}

void Slot::fill() {
    m_isFilled = true;
}

ShapeKind Slot::kind() const {
    return m_kind;
}

