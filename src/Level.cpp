#include "Level.h"
#include "Ball.h"
#include <algorithm>

Level::Level(const std::vector<std::string>& layout, sf::FloatRect area, float brickHeight)
{
    if (layout.empty() || layout[0].empty())
        return;

    float brickWidth = area.size.x / static_cast<float>(layout[0].size());

    for (std::size_t row = 0; row < layout.size(); ++row)
    {
        for (std::size_t col = 0; col < layout[row].size(); ++col)
        {
            sf::Vector2f position(area.position.x + static_cast<float>(col) * brickWidth,
                                  area.position.y + static_cast<float>(row) * brickHeight);
            addBrick(layout[row][col], position, {brickWidth, brickHeight});
        }
    }
}

Brick* Level::collide(Ball& ball)
{
    for (auto& brick : bricks)
    {
        if (ball.bounceFromRect(brick->getBounds()))
        {
            brick->hit();
            return brick.get();
        }
    }
    return nullptr;
}

void Level::removeDestroyed()
{
    bricks.erase(std::remove_if(bricks.begin(), bricks.end(),
                                [](const std::unique_ptr<Brick>& brick) { return brick->isDestroyed(); }),
                 bricks.end());
}

void Level::draw(sf::RenderTarget& target) const
{
    for (const auto& brick : bricks)
        brick->draw(target);
}

bool Level::isCleared() const
{
    return std::none_of(bricks.begin(), bricks.end(),
                        [](const std::unique_ptr<Brick>& brick) { return brick->isBreakable() && !brick->isDestroyed(); });
}

std::size_t Level::getBrickCount() const
{
    return bricks.size();
}

void Level::addBrick(char symbol, sf::Vector2f position, sf::Vector2f size)
{
    if (symbol == '#')
        bricks.push_back(std::make_unique<UnbreakableBrick>(position, size));
    else if (symbol >= '1' && symbol <= '9')
        bricks.push_back(std::make_unique<Brick>(position, size, symbol - '0'));
}
