#ifndef BOT_HPP
#define BOT_HPP
#include<SFML/Graphics.hpp>
#include "input.hpp"
#include"paddle.hpp"

//Creating 3 modes of difficulty for the bot:
enum class Difficulty {
	EASY,
	MEDIUM,
	HARD
};

class Bot {
public:
	Difficulty difficulty;

	Bot(Difficulty diff = Difficulty::MEDIUM) : difficulty(diff) {}

	void Movement(Paddle& botPaddle, const sf::CircleShape& ball, float deltaTime) {
		float speedMultiplier = 1.0f;
		float tolerance = 10.0f;

		// Adjust based on difficulty
		switch(difficulty) {
			case Difficulty::EASY:
				speedMultiplier = 0.6f;
				tolerance = 30.0f;
				break;
			case Difficulty::MEDIUM:
				speedMultiplier = 0.85f;
				tolerance = 15.0f;
				break;
			case Difficulty::HARD:
				speedMultiplier = 1.0f;
				tolerance = 5.0f;
				break;
		}

		float paddleCenterY = botPaddle.shape.getPosition().y + botPaddle.shape.getSize().y / 2;
		float ballCenterY = ball.getPosition().y + ball.getRadius();

		if (ballCenterY < paddleCenterY - tolerance) {
			botPaddle.move(-botPaddle.speed * deltaTime * speedMultiplier);
		}
		else if (ballCenterY > paddleCenterY + tolerance) {
			botPaddle.move(botPaddle.speed * deltaTime * speedMultiplier);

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