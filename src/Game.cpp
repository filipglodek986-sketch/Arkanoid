#include "Game.h"
#include "Config.h"
#include <algorithm>
#include <optional>

Game::Game()
    : window(sf::VideoMode({static_cast<unsigned int>(Config::Width), static_cast<unsigned int>(Config::Height)}),
             "Arkanoid", sf::Style::Titlebar | sf::Style::Close),
      state(GameState::Ready)
{
    window.setFramerateLimit(60);

    paddle = std::make_unique<Paddle>(sf::Vector2f((Config::Width - Config::PaddleWidth) / 2.f, Config::Height - 50.f),
                                      sf::Vector2f(Config::PaddleWidth, Config::PaddleHeight),
                                      Config::PaddleSpeed, Config::Width);
    ball = std::make_unique<Ball>(sf::Vector2f(0.f, 0.f), Config::BallRadius, Config::BallSpeed);

    resetBall();
}

void Game::run()
{
    sf::Clock clock;
    while (window.isOpen())
    {
        float dt = std::min(clock.restart().asSeconds(), 0.05f);
        processEvents();
        update(dt);
        render();
    }
}

void Game::processEvents()
{
    while (const std::optional event = window.pollEvent())
    {
        if (event->is<sf::Event::Closed>())
            window.close();
        else if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>())
            handleKey(keyPressed->code);
    }
}

void Game::handleKey(sf::Keyboard::Key key)
{
    if (key == sf::Keyboard::Key::Escape)
    {
        window.close();
    }
    else if (key == sf::Keyboard::Key::Space && state == GameState::Ready)
    {
        ball->launch();
        state = GameState::Playing;
    }
}

void Game::update(float dt)
{
    paddle->setDirection(readPaddleDirection());
    paddle->update(dt);

    if (state == GameState::Ready)
    {
        ball->followPaddle(*paddle);
        return;
    }

    ball->update(dt);
    ball->bounceFromWalls(getFieldArea());
    ball->bounceFromPaddle(*paddle);

    if (ball->isBelow(Config::Height))
        resetBall();
}

void Game::render()
{
    window.clear(sf::Color(20, 20, 30));
    paddle->draw(window);
    ball->draw(window);
    window.display();
}

void Game::resetBall()
{
    ball->reset();
    ball->followPaddle(*paddle);
    state = GameState::Ready;
}

int Game::readPaddleDirection() const
{
    int direction = 0;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A))
        direction -= 1;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D))
        direction += 1;
    return direction;
}

sf::FloatRect Game::getFieldArea() const
{
    return sf::FloatRect({0.f, 0.f}, {Config::Width, Config::Height});
}
