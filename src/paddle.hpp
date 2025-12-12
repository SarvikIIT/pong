#ifndef PADDLE_HPP
#define PADDLE_HPP
#include <SFML/Graphics.hpp>

class Paddle {
public:
    sf::RectangleShape shape;
    float speed = 650.0f;
    Paddle(float posX, float posY) {
        shape.setSize(sf::Vector2f(50, 500));
        shape.setOutlineThickness(5);
        shape.setPosition({ posX, posY });
        shape.setFillColor(sf::Color::White);
    }
    void move(float dy) {
        auto pos = shape.getPosition();
        float newY = pos.y + dy;
        if (newY < 0) newY = 0;
        if (newY > 1200 - shape.getSize().y) newY = 1200 - shape.getSize().y;
        shape.setPosition({ pos.x, newY });
    }
};

#endif
