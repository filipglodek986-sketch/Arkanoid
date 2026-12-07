#pragma once
#include "Ball.h"
#include "Hud.h"
#include "Level.h"
#include "Paddle.h"
#include "Player.h"
#include <SFML/Graphics.hpp>
#include <memory>

enum class GameState
{
    Ready,
    Playing,
    Paused,
    GameOver,
    Victory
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
    void handleBrickCollision();
    void checkBallLost();
    void checkLevelCleared();
    void render();

    void loadLevel(int index);
    void resetBall();
    void restart();
    int readPaddleDirection() const;
    sf::FloatRect getFieldArea() const;

    sf::RenderWindow window;
    sf::Font font;
    std::unique_ptr<Hud> hud;
    std::unique_ptr<Paddle> paddle;
    std::unique_ptr<Ball> ball;
    std::unique_ptr<Level> level;
    Player player;
    GameState state;
    int levelIndex;
};
