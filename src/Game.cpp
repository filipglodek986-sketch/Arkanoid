#include "Game.h"
#include "Config.h"
#include "LevelLibrary.h"
#include <algorithm>
#include <optional>
#include <random>
#include <stdexcept>
#include <string>

Game::Game()
    : window(sf::VideoMode({static_cast<unsigned int>(Config::Width), static_cast<unsigned int>(Config::Height)}),
             "Arkanoid", sf::Style::Titlebar | sf::Style::Close),
      player(Config::StartLives),
      bonusFactory(std::random_device{}(), Config::BonusChance),
      state(GameState::Ready),
      levelIndex(0)
{
    window.setFramerateLimit(60);

    if (!font.openFromFile(Config::FontPath))
        throw std::runtime_error("Nie mozna wczytac czcionki: " + std::string(Config::FontPath));

    hud = std::make_unique<Hud>(font);
    paddle = std::make_unique<Paddle>(sf::Vector2f((Config::Width - Config::PaddleWidth) / 2.f, Config::Height - 50.f),
                                      sf::Vector2f(Config::PaddleWidth, Config::PaddleHeight),
                                      Config::PaddleSpeed, Config::Width);
    ball = std::make_unique<Ball>(sf::Vector2f(0.f, 0.f), Config::BallRadius, Config::BallSpeed);

    loadLevel(0);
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
        hud->hideMessage();
    }
    else if (key == sf::Keyboard::Key::P)
    {
        if (state == GameState::Playing)
        {
            state = GameState::Paused;
            hud->showMessage("PAUZA");
        }
        else if (state == GameState::Paused)
        {
            state = GameState::Playing;
            hud->hideMessage();
        }
    }
    else if (key == sf::Keyboard::Key::Enter && (state == GameState::GameOver || state == GameState::Victory))
    {
        restart();
    }
}

void Game::update(float dt)
{
    hud->update(player, levelIndex + 1);

    if (state != GameState::Ready && state != GameState::Playing)
        return;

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

    handleBrickCollision();
    updateBonuses(dt);
    checkBallLost();
    checkLevelCleared();
}

void Game::handleBrickCollision()
{
    Brick* brick = level->collide(*ball);
    if (brick == nullptr)
        return;

    ball->changeSpeed(1.02f);

    if (brick->isDestroyed())
    {
        player.addPoints(brick->getPoints());
        std::unique_ptr<Bonus> bonus = bonusFactory.tryCreate(brick->getCenter());
        if (bonus)
            bonuses.push_back(std::move(bonus));
    }

    level->removeDestroyed();
}

void Game::updateBonuses(float dt)
{
    for (auto& bonus : bonuses)
    {
        bonus->update(dt);
        if (bonus->getBounds().findIntersection(paddle->getBounds()).has_value())
            bonus->collect(*paddle, *ball, player);
    }

    bonuses.erase(std::remove_if(bonuses.begin(), bonuses.end(),
                                 [](const std::unique_ptr<Bonus>& bonus) { return bonus->isCollected() || bonus->isBelow(Config::Height); }),
                  bonuses.end());
}

void Game::checkBallLost()
{
    if (!ball->isBelow(Config::Height))
        return;

    player.loseLife();
    bonuses.clear();

    if (player.isAlive())
    {
        resetBall();
    }
    else
    {
        state = GameState::GameOver;
        hud->showMessage("KONIEC GRY - Enter od nowa");
    }
}

void Game::checkLevelCleared()
{
    if (state != GameState::Playing || !level->isCleared())
        return;

    if (levelIndex + 1 < LevelLibrary::getCount())
    {
        loadLevel(levelIndex + 1);
    }
    else
    {
        state = GameState::Victory;
        hud->showMessage("WYGRANA! Enter od nowa");
    }
}

void Game::render()
{
    window.clear(sf::Color(20, 20, 30));

    level->draw(window);
    for (const auto& bonus : bonuses)
        bonus->draw(window);
    paddle->draw(window);
    ball->draw(window);
    hud->draw(window);

    window.display();
}

void Game::loadLevel(int index)
{
    levelIndex = index;
    sf::FloatRect area({20.f, Config::HudHeight + 40.f}, {Config::Width - 40.f, Config::BrickHeight});
    level = std::make_unique<Level>(LevelLibrary::getLayout(index), area, Config::BrickHeight);
    bonuses.clear();
    resetBall();
}

void Game::resetBall()
{
    paddle->resetWidth();
    ball->reset();
    ball->followPaddle(*paddle);
    state = GameState::Ready;
    hud->showMessage("SPACJA - start");
}

void Game::restart()
{
    player = Player(Config::StartLives);
    loadLevel(0);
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
    return sf::FloatRect({0.f, Config::HudHeight}, {Config::Width, Config::Height - Config::HudHeight});
}
