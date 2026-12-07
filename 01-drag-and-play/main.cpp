#include <SFML/Graphics.hpp>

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

            // catch the resize events
            if (const auto* resized = event->getIf<sf::Event::Resized>())
            {
                // update the view to the new size of the window
                sf::FloatRect visibleArea({0.f, 0.f}, sf::Vector2f(resized->size));
                window.setView(sf::View(visibleArea));
            }
            
            if (const auto* click = event->getIf<sf::Event::MouseButtonPressed>()) {
                
                sf::Vector2f mouse = window.mapPixelToCoords(click->position); 
                sf::FloatRect bounds = triangle.getGlobalBounds();
                if (bounds.contains(mouse)) {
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