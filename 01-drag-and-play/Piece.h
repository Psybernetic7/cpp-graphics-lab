#pragma once

#include "ShapeKind.h"
#include <SFML/Graphics/ConvexShape.hpp>
#include <SFML/System/Vector2.hpp>
#include <SFML/Graphics/RenderTarget.hpp>

class Piece {
    public:
        Piece(sf::Vector2f centre, sf::ConvexShape shape, ShapeKind kind);
        void draw(sf::RenderTarget& target) const;
        bool contains(sf::Vector2f point) const;
        void moveTo(sf::Vector2f point);
        sf::Vector2f position() const;
        void lock();
        bool isLocked() const;

        ShapeKind kind() const;

    private:
        sf::ConvexShape m_shape;
        ShapeKind m_kind;
        bool m_isLocked = false;
};



