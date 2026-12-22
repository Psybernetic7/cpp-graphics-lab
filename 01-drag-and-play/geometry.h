#pragma once
#include <SFML/System/Vector2.hpp>
#include <vector>

bool isPointInTriangle(sf::Vector2f a, sf::Vector2f b, sf::Vector2f c, sf::Vector2f p);
bool isPointInPolygon(const std::vector<sf::Vector2f>& corners, sf::Vector2f p);