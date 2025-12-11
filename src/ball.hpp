#ifndef BALL_HPP
#define BALL_HPP
#include <SFML/Graphics.hpp>

class Ball {
public:
	sf::CircleShape ball;
	float speedX = 777.0f;
	float speedY = 777.0f;
	Ball(float posX, float posY) {
		ball.setRadius(25);
		ball.setOutlineThickness(5);
		ball.setPosition({ posX, posY });
		ball.setFillColor(sf::Color::White);
	}
	void move(float deltaTime) {
		auto pos = ball.getPosition();
		float newX = pos.x + speedX * deltaTime;
		float newY = pos.y + speedY * deltaTime;
		ball.setPosition({ newX, newY });
	}
	void collideWithTopBottom() {
		speedY = -speedY;
	}
	void collideWithPaddle() {
		speedX = -speedX;
	}
};
	
#endif
