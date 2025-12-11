
 // HAR HAR MAHADEV
#include <SFML/Graphics.hpp>
#include <iostream>
#include "paddle.hpp"
#include "input.hpp"
#include "ball.hpp"

int main() {
    sf::RenderWindow screen(sf::VideoMode({1920, 1200}), "PONG");
    Paddle leftPaddle(50, 50);
    Paddle rightPaddle(1800-50,50);
    Ball ball(100, 600);
	sf::Clock clock; //Time to compute speed independent movement
    while (screen.isOpen()) {
        screen.clear();
        float deltaTime = clock.restart().asSeconds();
        while (auto event = screen.pollEvent()) {
            if (event->is<sf::Event::Closed>())
                screen.close(); //Sudden close exit:
        }
        Input::handle(leftPaddle, deltaTime);
        ball.move(deltaTime);
        auto ballPos = ball.ball.getPosition();
        if (ballPos.y <= 0 || ballPos.y >= 1200 - ball.ball.getRadius() * 2) {
            ball.collideWithTopBottom();
        }
        if (ball.ball.getGlobalBounds().findIntersection(leftPaddle.shape.getGlobalBounds())) {
            ball.collideWithPaddle();
        }
        if (ball.ball.getGlobalBounds().findIntersection(rightPaddle.shape.getGlobalBounds())) {
            ball.collideWithPaddle();
        }
        screen.draw(leftPaddle.shape);
        screen.draw(rightPaddle.shape);
        screen.draw(ball.ball);
        screen.display();
    }
}
