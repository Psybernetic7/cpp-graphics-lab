#pragma once
#include <SFML/Graphics/ConvexShape.hpp>
#include <SFML/Graphics/Shape.hpp>
#include <SFML/System/Vector2.hpp>
#include <SFML/Graphics/RenderTarget.hpp>
#include "ShapeKind.h"

class Slot {
    public:
        Slot(sf::Vector2f centre, sf::ConvexShape shape, ShapeKind kind);
        void draw(sf::RenderTarget& target) const;
        sf::Vector2f centre() const;
        bool isCloseToSnap(sf::Vector2f point) const;
        bool isFilled() const;
        void fill();

        ShapeKind kind() const;

    private:
        sf::Vector2f m_centre;
        sf::ConvexShape m_shape;
        ShapeKind m_kind;
        bool m_isFilled = false;
};