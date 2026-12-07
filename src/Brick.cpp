#include "Brick.h"

Brick::Brick(sf::Vector2f position, sf::Vector2f size, int hitPoints)
    : Entity(position, size), hitPoints(hitPoints), maxHitPoints(hitPoints)
{
}

void Brick::update(float)
{
}

void Brick::draw(sf::RenderTarget& target) const
{
    sf::RectangleShape shape(getSize() - sf::Vector2f(4.f, 4.f));
    shape.setPosition(getPosition() + sf::Vector2f(2.f, 2.f));
    shape.setFillColor(getColor());
    target.draw(shape);
}

void Brick::hit()
{
    if (hitPoints > 0)
        --hitPoints;
}

bool Brick::isBreakable() const
{
    return true;
}

bool Brick::isDestroyed() const
{
    return hitPoints <= 0;
}

int Brick::getHitPoints() const
{
    return hitPoints;
}

int Brick::getPoints() const
{
    return maxHitPoints * 10;
}

sf::Color Brick::getColor() const
{
    if (hitPoints >= 3)
        return sf::Color(220, 70, 70);
    if (hitPoints == 2)
        return sf::Color(240, 200, 60);
    return sf::Color(80, 200, 120);
}

UnbreakableBrick::UnbreakableBrick(sf::Vector2f position, sf::Vector2f size)
    : Brick(position, size, 1)
{
}

void UnbreakableBrick::hit()
{
}

bool UnbreakableBrick::isBreakable() const
{
    return false;
}

sf::Color UnbreakableBrick::getColor() const
{
    return sf::Color(130, 130, 140);
}
