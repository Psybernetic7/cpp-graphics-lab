#include <SFML/Graphics.hpp>

bool isPointInTriangle(sf::Vector2f a, sf::Vector2f b, sf::Vector2f c, sf::Vector2f p);

int main()
{
    sf::RenderWindow window(sf::VideoMode({800u, 600u}), "TRIANGLE");

    window.setFramerateLimit(60);

    sf::ConvexShape triangle(3);   // how many corners
    triangle.setPoint(0, {0.f, -100.f}); //top
    triangle.setPoint(1, {100.f, 100.f}); //bottom-right
    triangle.setPoint(2, {-100.f, 100.f}); //bottom-left
    triangle.setFillColor(sf::Color::Green);    
    triangle.setPosition({400.f, 300.f});
    
    bool isDragging = false;
    sf::Vector2f offset = {0.f, 0.f}; 

    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }

            // Resize handler
            if (const auto* resized = event->getIf<sf::Event::Resized>())
            {
                float windowRatio = static_cast<float>(resized->size.x) / static_cast<float>(resized->size.y);
                float viewRatio = 800.f / 600.f;

                sf::FloatRect viewport({0.f, 0.f}, {1.f, 1.f});
                if (windowRatio > viewRatio) {
                    viewport.size.x = viewRatio / windowRatio;
                    viewport.position.x = (1.f - viewport.size.x) / 2.f;
                } else {
                    viewport.size.y = windowRatio / viewRatio;
                    viewport.position.y = (1.f - viewport.size.y) / 2.f;
                }

                sf::View view(sf::FloatRect({0.f, 0.f}, {800.f, 600.f}));
                view.setViewport(viewport);
                window.setView(view);
            }
            
            //click handler
            if (const auto* click = event->getIf<sf::Event::MouseButtonPressed>()) {
                
                sf::Vector2f mouse = window.mapPixelToCoords(click->position); 
                sf::Vector2f a = triangle.getTransform().transformPoint(triangle.getPoint(0));
                sf::Vector2f b = triangle.getTransform().transformPoint(triangle.getPoint(1));
                sf::Vector2f c = triangle.getTransform().transformPoint(triangle.getPoint(2));
                if (isPointInTriangle(a, b, c, mouse)) {
                    isDragging = true;
                    offset = triangle.getPosition() - mouse;
                }

            }

            if (const auto* drag = event->getIf<sf::Event::MouseMoved>()) {
                if(isDragging) {
                    triangle.setPosition(window.mapPixelToCoords(drag->position) + offset);   // changed
                }
            }

            if (event->is<sf::Event::MouseButtonReleased>()) {
                isDragging = false; 
            }
        }

        
        window.clear();
        window.draw(triangle);
        window.display();
    }
}

float cross(sf::Vector2f u, sf::Vector2f v)
{
    return u.x * v.y - u.y * v.x;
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