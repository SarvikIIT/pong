
 // HAR HAR MAHADEV
#include <SFML/Graphics.hpp>
#include <iostream>
#include "paddle.hpp"
#include "input.hpp"
#include "ball.hpp"
#include "bot.hpp"
#include <TGUI/TGUI.hpp>
#include <TGUI/Backend/SFML-Graphics.hpp>

enum class GameState {
    MENU,
    PLAYING,
    PAUSED,
    GAME_OVER
};

void resetGame(Paddle& leftPaddle, Paddle& rightPaddle, Ball& ball, int& leftScore, int& rightScore) {
    leftPaddle.shape.setPosition({50, 50});
    rightPaddle.shape.setPosition({1800-50, 50});
    ball.ball.setPosition({1920/2, 1200/2});
    ball.speedX = 777.0f;
    ball.speedY = 777.0f;
    leftScore = 0;
    rightScore = 0;
}
#include <TGUI/tgui.hpp>

int main() {
    // Game elements:
    sf::RenderWindow screen(sf::VideoMode({1920, 1200}), "PONG");
    tgui::Gui gui{screen};

    GameState currentState = GameState::MENU;

    Paddle leftPaddle(50, 50);
    Paddle rightPaddle(1800-50,50);
    Ball ball(100, 600);
    Bot rightBot(Difficulty::MEDIUM);

	//Score and clock:
	sf::Clock clock;
    int leftScore = 0;
    int rightScore = 0;
    const int WIN_SCORE = 5;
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

    // UI Elements
    auto menuPanel = tgui::Panel::create();
    menuPanel->setSize(600, 700);
    menuPanel->setPosition(1920/2 - 300, 250);
    gui.add(menuPanel);

    auto titleLabel = tgui::Label::create("PONG");
    titleLabel->setTextSize(80);
    titleLabel->setPosition(200, 30);
    menuPanel->add(titleLabel);

    auto controlsLabel = tgui::Label::create("Controls:\nPlayer: W/S Keys\n\nSelect Difficulty:");
    controlsLabel->setTextSize(30);
    controlsLabel->setPosition(150, 150);
    menuPanel->add(controlsLabel);

    auto easyButton = tgui::Button::create("EASY");
    easyButton->setSize(500, 60);
    easyButton->setPosition(50, 300);
    menuPanel->add(easyButton);

    auto mediumButton = tgui::Button::create("MEDIUM");
    mediumButton->setSize(500, 60);
    mediumButton->setPosition(50, 380);
    menuPanel->add(mediumButton);

    auto hardButton = tgui::Button::create("HARD");
    hardButton->setSize(500, 60);
    hardButton->setPosition(50, 460);
    menuPanel->add(hardButton);

    auto quitButton = tgui::Button::create("QUIT");
    quitButton->setSize(500, 60);
    quitButton->setPosition(50, 580);
    menuPanel->add(quitButton);

    // Pause Panel
    auto pausePanel = tgui::Panel::create();
    pausePanel->setSize(400, 300);
    pausePanel->setPosition(1920/2 - 200, 450);
    pausePanel->setVisible(false);
    gui.add(pausePanel);

    auto pauseLabel = tgui::Label::create("PAUSED");
    pauseLabel->setTextSize(50);
    pauseLabel->setPosition(120, 30);
    pausePanel->add(pauseLabel);

    auto resumeButton = tgui::Button::create("RESUME");
    resumeButton->setSize(300, 60);
    resumeButton->setPosition(50, 120);
    pausePanel->add(resumeButton);

    auto mainMenuButton = tgui::Button::create("MAIN MENU");
    mainMenuButton->setSize(300, 60);
    mainMenuButton->setPosition(50, 200);
    pausePanel->add(mainMenuButton);

    // Game Over Panel
    auto gameOverPanel = tgui::Panel::create();
    gameOverPanel->setSize(500, 350);
    gameOverPanel->setPosition(1920/2 - 250, 425);
    gameOverPanel->setVisible(false);
    gui.add(gameOverPanel);

    auto gameOverLabel = tgui::Label::create("GAME OVER");
    gameOverLabel->setTextSize(50);
    gameOverLabel->setPosition(100, 30);
    gameOverPanel->add(gameOverLabel);

    auto winnerLabel = tgui::Label::create("");
    winnerLabel->setTextSize(35);
    winnerLabel->setPosition(150, 120);
    gameOverPanel->add(winnerLabel);

    auto playAgainButton = tgui::Button::create("PLAY AGAIN");
    playAgainButton->setSize(400, 60);
    playAgainButton->setPosition(50, 180);
    gameOverPanel->add(playAgainButton);

    auto menuButton = tgui::Button::create("MAIN MENU");
    menuButton->setSize(400, 60);
    menuButton->setPosition(50, 260);
    gameOverPanel->add(menuButton);

    // Button callbacks
    easyButton->onClick([&]() {
        rightBot.difficulty = Difficulty::EASY;
        resetGame(leftPaddle, rightPaddle, ball, leftScore, rightScore);
        currentState = GameState::PLAYING;
        menuPanel->setVisible(false);
        clock.restart();
    });

    mediumButton->onClick([&]() {
        rightBot.difficulty = Difficulty::MEDIUM;
        resetGame(leftPaddle, rightPaddle, ball, leftScore, rightScore);
        currentState = GameState::PLAYING;
        menuPanel->setVisible(false);
        clock.restart();
    });

    hardButton->onClick([&]() {
        rightBot.difficulty = Difficulty::HARD;
        resetGame(leftPaddle, rightPaddle, ball, leftScore, rightScore);
        currentState = GameState::PLAYING;
        menuPanel->setVisible(false);
        clock.restart();
    });

    quitButton->onClick([&]() {
        screen.close();
    });

    resumeButton->onClick([&]() {
        currentState = GameState::PLAYING;
        pausePanel->setVisible(false);
        clock.restart();
    });

    mainMenuButton->onClick([&]() {
        currentState = GameState::MENU;
        pausePanel->setVisible(false);
        menuPanel->setVisible(true);
        resetGame(leftPaddle, rightPaddle, ball, leftScore, rightScore);
    });

    playAgainButton->onClick([&]() {
        resetGame(leftPaddle, rightPaddle, ball, leftScore, rightScore);
        currentState = GameState::PLAYING;
        gameOverPanel->setVisible(false);
        clock.restart();
    });

    menuButton->onClick([&]() {
        currentState = GameState::MENU;
        gameOverPanel->setVisible(false);
        menuPanel->setVisible(true);
        resetGame(leftPaddle, rightPaddle, ball, leftScore, rightScore);
    });

	//Main game loop:

    while (screen.isOpen()) {
        while (auto event = screen.pollEvent()) {
            if (event->is<sf::Event::Closed>())
                screen.close();

            gui.handleEvent(*event);

            // ESC key for pause
            if (const auto* keyEvent = event->getIf<sf::Event::KeyPressed>()) {
                if (keyEvent->code == sf::Keyboard::Key::Escape) {
                    if (currentState == GameState::PLAYING) {
                        currentState = GameState::PAUSED;
                        pausePanel->setVisible(true);
                    } else if (currentState == GameState::PAUSED) {
                        currentState = GameState::PLAYING;
                        pausePanel->setVisible(false);
                        clock.restart();
                    }
                }
            }
        }

        screen.clear();

        if (currentState == GameState::PLAYING) {
            float deltaTime = clock.restart().asSeconds();

            // Movement and collision handling:
            Input::handle(leftPaddle, deltaTime);
            rightBot.Movement(rightPaddle, ball.ball, deltaTime);
            ball.move(deltaTime);

            auto ballPos = ball.ball.getPosition();

            // Wall collisions
            if (ballPos.y <= 0 && ball.speedY < 0) {
                ball.collideWithTopBottom();
                ball.ball.setPosition({ballPos.x, 0});
            }
            if (ballPos.y >= 1200 - ball.ball.getRadius() * 2 && ball.speedY > 0) {
                ball.collideWithTopBottom();
                ball.ball.setPosition({ballPos.x, 1200 - ball.ball.getRadius() * 2});
            }

            // Paddle collisions
            if (ball.ball.getGlobalBounds().findIntersection(leftPaddle.shape.getGlobalBounds()) && ball.speedX < 0) {
                ball.collideWithPaddle();
                float paddleRight = leftPaddle.shape.getPosition().x + leftPaddle.shape.getSize().x;
                ball.ball.setPosition({paddleRight, ballPos.y});
            }
            if (ball.ball.getGlobalBounds().findIntersection(rightPaddle.shape.getGlobalBounds()) && ball.speedX > 0) {
                ball.collideWithPaddle();
                float paddleLeft = rightPaddle.shape.getPosition().x - ball.ball.getRadius() * 2;
                ball.ball.setPosition({paddleLeft, ballPos.y});
            }

            // Scoring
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

            // Check for game over
            if (leftScore >= WIN_SCORE || rightScore >= WIN_SCORE) {
                currentState = GameState::GAME_OVER;
                gameOverPanel->setVisible(true);
                if (leftScore >= WIN_SCORE) {
                    winnerLabel->setText("You Win!");
                } else {
                    winnerLabel->setText("Bot Wins!");
                }
            }

            // Score Rendering:
            scoreText.setString(std::to_string(leftScore) + "  :  " + std::to_string(rightScore));

            // Drawing everything:
            screen.draw(leftPaddle.shape);
            screen.draw(rightPaddle.shape);
            screen.draw(ball.ball);
            screen.draw(scoreText);
        }

        gui.draw();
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
