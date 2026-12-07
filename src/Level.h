#pragma once
#include "Brick.h"
#include <memory>
#include <string>
#include <vector>

class Ball;

class Level
{
public:
    Level(const std::vector<std::string>& layout, sf::FloatRect area, float brickHeight);

    Brick* collide(Ball& ball);
    void removeDestroyed();
    void draw(sf::RenderTarget& target) const;

    bool isCleared() const;
    std::size_t getBrickCount() const;

private:
    void addBrick(char symbol, sf::Vector2f position, sf::Vector2f size);

    std::vector<std::unique_ptr<Brick>> bricks;
};
