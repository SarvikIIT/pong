#ifndef INPUT_HPP
#define INPUT_HPP
#include <SFML/Window.hpp>
#include<SFML/Graphics.hpp>
#include "paddle.hpp"

class Input {
public:
    static void handle(Paddle& p, float deltaTime) {
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W)) {
            p.move(-p.speed * deltaTime);
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S)) {
            p.move(p.speed * deltaTime);
        }
    }
};

#endif
