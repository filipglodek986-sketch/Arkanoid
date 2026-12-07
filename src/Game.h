#pragma once
#include "Ball.h"
#include "Paddle.h"
#include <SFML/Graphics.hpp>
#include <memory>

enum class GameState
{
    Ready,
    Playing
};

class Game
{
public:
    Game();
    void run();

private:
    void processEvents();
    void handleKey(sf::Keyboard::Key key);
    void update(float dt);
    void render();

    void resetBall();
    int readPaddleDirection() const;
    sf::FloatRect getFieldArea() const;

    sf::RenderWindow window;
    std::unique_ptr<Paddle> paddle;
    std::unique_ptr<Ball> ball;
    GameState state;
};
