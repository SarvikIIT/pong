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
		speedX = -speedX*1.05;
		speedY = speedY * 1.05;
		if (speedX > 1500.0f) speedX = (speedX > 0) ? 1500.0f : -1500.0f;
		if (speedY > 1500.0f) speedY = (speedY > 0) ? 1500.0f : -1500.0f;
	}
	void ReverseX() {
		speedX = -speedX;
	}
};
	
#endif
