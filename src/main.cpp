
 // HAR HAR MAHADEV
#include <SFML/Graphics.hpp>
#include <iostream>
#include "paddle.hpp"
#include "input.hpp"
#include "ball.hpp"
#include "bot.hpp"
#include <TGUI/tgui.hpp>

int main() {
    // Game elements:
    sf::RenderWindow screen(sf::VideoMode({1920, 1200}), "PONG");
    Paddle leftPaddle(50, 50);
    Paddle rightPaddle(1800-50,50);
    Ball ball(100, 600);
    Bot rightBot;

	//Score and clock:
	sf::Clock clock; //Time to compute speed independent movement
    int leftScore = 0;
    int rightScore = 0;

	//Font and text for score display:
    sf::Font font;
    if (!font.openFromFile("C:/Windows/Fonts/arial.ttf")) {
        std::cerr<<"Error loading font!"<< std::endl;
    }
    sf::Text scoreText(font,"");
    scoreText.setFont(font);
    scoreText.setCharacterSize(60);
    scoreText.setFillColor(sf::Color::White);
    scoreText.setPosition({1920/2 - 100, 50});

	//Main game loop:

    while (screen.isOpen()) {
        screen.clear();
        float deltaTime = clock.restart().asSeconds();
		// Event polling:
        while (auto event = screen.pollEvent()) {
            if (event->is<sf::Event::Closed>())
                screen.close(); //Sudden close exit:
        }
		//Movement and collision handling:
        Input::handle(leftPaddle, deltaTime);
        Bot::Movement(rightPaddle, ball.ball, deltaTime);
        ball.move(deltaTime);
        auto ballPos = ball.ball.getPosition();
        if (ballPos.y <= 0 && ball.speedY < 0) {
            ball.collideWithTopBottom();
            ball.ball.setPosition({ballPos.x, 0});
        }
		//To counter sticking to bottom edge:
        if (ballPos.y >= 1200 - ball.ball.getRadius() * 2 && ball.speedY > 0) {
            ball.collideWithTopBottom();
            ball.ball.setPosition({ballPos.x, 1200 - ball.ball.getRadius() * 2});
        }
        if (ball.ball.getGlobalBounds().findIntersection(leftPaddle.shape.getGlobalBounds()) && ball.speedX < 0) {
            ball.collideWithPaddle();
            float paddleRight = leftPaddle.shape.getPosition().x + leftPaddle.shape.getSize().x;
            ball.ball.setPosition({paddleRight, ballPos.y});
        }
		//To counter sticking to right paddle:
        if (ball.ball.getGlobalBounds().findIntersection(rightPaddle.shape.getGlobalBounds()) && ball.speedX > 0) {
            ball.collideWithPaddle();
            float paddleLeft = rightPaddle.shape.getPosition().x - ball.ball.getRadius() * 2;
            ball.ball.setPosition({paddleLeft, ballPos.y});
        }
        if (ballPos.x <= 0) {
            rightScore++;
            ball.ball.setPosition({1920/2, 1200/2});
            ball.speedX = 777.0f;
            ball.speedY = 777.0f;
        }
        if (ballPos.x >= 1920) {
            leftScore++;
            ball.ball.setPosition({1920/2, 1200/2});
            ball.speedX = -777.0f;
            ball.speedY = 777.0f;
        }
		//Score Rendering:
        scoreText.setString(std::to_string(leftScore) + "  :  " + std::to_string(rightScore));
		//Drawing everything:
        screen.draw(leftPaddle.shape);
        screen.draw(rightPaddle.shape);
        screen.draw(ball.ball);
        screen.draw(scoreText);
        screen.display();
    }
}
