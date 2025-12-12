#ifndef BOT_HPP
#define BOT_HPP
#include<SFML/Graphics.hpp>
#include "input.hpp"
#include"paddle.hpp"


class Bot {
public:
	static void Movement(Paddle& botPaddle, const sf::CircleShape& ball, float deltaTime) {
		float paddleCenterY = botPaddle.shape.getPosition().y + botPaddle.shape.getSize().y / 2;
		float ballCenterY = ball.getPosition().y + ball.getRadius();
		if (ballCenterY < paddleCenterY - 10) {
			botPaddle.move(-botPaddle.speed * deltaTime);
		}
		else if (ballCenterY > paddleCenterY + 10) {
			botPaddle.move(botPaddle.speed * deltaTime);
		}
	}
};
#endif