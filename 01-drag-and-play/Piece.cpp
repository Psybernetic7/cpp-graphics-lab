#include "Piece.h"
#include "ShapeKind.h"
#include <SFML/System/Vector2.hpp>
#include <vector>
#include "geometry.h"

Piece::Piece(sf::Vector2f centre, sf::ConvexShape shape, ShapeKind kind)
    : m_shape(shape), m_kind(kind)
{
    m_shape.setPosition(centre);
}

void Piece::draw(sf::RenderTarget& target) const
{
    target.draw(m_shape);
}

void Piece::moveTo(sf::Vector2f point) {
    m_shape.setPosition(point);
}

sf::Vector2f Piece::position() const {
    return m_shape.getPosition();
}

void Piece::lock() {
    m_isLocked = true;
}

bool Piece::isLocked() const {
    return m_isLocked;
}

ShapeKind Piece::kind() const {
    return m_kind;
}

bool Piece::contains(sf::Vector2f point) const {
    std::vector<sf::Vector2f> corners;
    for (std::size_t i = 0; i < m_shape.getPointCount(); i++) {
        corners.push_back(m_shape.getTransform().transformPoint(m_shape.getPoint(i)));
    }
    return isPointInPolygon(corners, point);
}