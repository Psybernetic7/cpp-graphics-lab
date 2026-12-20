#pragma once
#include <SFML/Graphics/ConvexShape.hpp>
#include <SFML/System/Vector2.hpp>
#include <SFML/Graphics/RenderTarget.hpp>

class Slot {
    public:
        Slot(sf::Vector2f centre, sf::ConvexShape shape);
        void draw(sf::RenderTarget& target) const;
        sf::Vector2f centre() const;
        bool isCloseToSnap(sf::Vector2f point) const;
        bool isFilled() const;
        void fill();

    private:
        sf::Vector2f m_centre;
        sf::ConvexShape m_shape;
        bool m_isFilled = false;
};