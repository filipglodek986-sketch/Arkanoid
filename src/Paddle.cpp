#include "Paddle.h"
#include <algorithm>

Paddle::Paddle(sf::Vector2f position, sf::Vector2f size, float speed, float fieldWidth)
    : Entity(position, size),
      speed(speed),
      fieldWidth(fieldWidth),
      direction(0)
{
}

void Paddle::setDirection(int newDirection)
{
    direction = std::clamp(newDirection, -1, 1);
}

void Paddle::update(float dt)
{
    sf::Vector2f pos = getPosition();
    pos.x += direction * speed * dt;
    setPosition(pos);
    keepInsideField();
}

void Paddle::draw(sf::RenderTarget& target) const
{
    sf::RectangleShape shape(getSize());
    shape.setPosition(getPosition());
    shape.setFillColor(sf::Color(70, 160, 255));
    target.draw(shape);
}

void Paddle::keepInsideField()
{
    sf::Vector2f pos = getPosition();
    pos.x = std::clamp(pos.x, 0.f, fieldWidth - getSize().x);
    setPosition(pos);
}
