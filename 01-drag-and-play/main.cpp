#include <SFML/Graphics.hpp>
#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/ConvexShape.hpp>
#include "geometry.h"
#include "Slot.h"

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

    sf::ConvexShape outline(3);
    outline.setPoint(0, {0.f, -100.f});    //top
    outline.setPoint(1, {100.f, 100.f});   //bottom-right
    outline.setPoint(2, {-100.f, 100.f});  //bottom-left
    outline.setFillColor(sf::Color::Transparent);
    outline.setOutlineThickness(3.f);

    Slot slot({150.f, 250.f}, outline);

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
        slot.draw(window);
        window.draw(triangle);
        window.display();
    }
}