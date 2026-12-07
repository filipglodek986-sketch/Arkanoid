#include "Ball.h"
#include <algorithm>
#include <cmath>

Ball::Ball(sf::Vector2f position, float radius, float speed)
    : Entity(position, {radius * 2.f, radius * 2.f}),
      radius(radius),
      baseSpeed(speed),
      speed(speed),
      velocity(0.f, 0.f),
      launched(false)
{
}

void Ball::update(float dt)
{
    if (!launched)
        return;

    setPosition(getPosition() + velocity * dt);
}

void Ball::draw(sf::RenderTarget& target) const
{
    sf::CircleShape shape(radius);
    shape.setPosition(getPosition());
    shape.setFillColor(sf::Color::White);
    target.draw(shape);
}

void Ball::launch()
{
    launched = true;
    velocity = {speed * 0.5f, -speed * 0.866f};
}

void Ball::reset()
{
    launched = false;
    speed = baseSpeed;
    velocity = {0.f, 0.f};
}

void Ball::followPaddle(const Paddle& paddle)
{
    setPosition({paddle.getCenter().x - radius, paddle.getPosition().y - radius * 2.f - 1.f});
}

void Ball::bounceFromWalls(const sf::FloatRect& field)
{
    sf::Vector2f pos = getPosition();
    float right = field.position.x + field.size.x;

    if (pos.x < field.position.x)
    {
        pos.x = field.position.x;
        velocity.x = std::abs(velocity.x);
    }
    if (pos.x + getSize().x > right)
    {
        pos.x = right - getSize().x;
        velocity.x = -std::abs(velocity.x);
    }
    if (pos.y < field.position.y)
    {
        pos.y = field.position.y;
        velocity.y = std::abs(velocity.y);
    }

    setPosition(pos);
}

bool Ball::bounceFromPaddle(const Paddle& paddle)
{
    if (!launched || velocity.y <= 0.f)
        return false;

    if (!getBounds().findIntersection(paddle.getBounds()).has_value())
        return false;

    float halfWidth = paddle.getSize().x / 2.f;
    float offset = std::clamp((getCenter().x - paddle.getCenter().x) / halfWidth, -1.f, 1.f);

    velocity.x = speed * offset * 0.8f;
    velocity.y = -std::sqrt(speed * speed - velocity.x * velocity.x);
    setPosition({getPosition().x, paddle.getPosition().y - getSize().y});
    return true;
}

void Ball::setVelocity(sf::Vector2f newVelocity)
{
    velocity = newVelocity;
}

sf::Vector2f Ball::getVelocity() const
{
    return velocity;
}

float Ball::getSpeed() const
{
    return speed;
}

float Ball::getRadius() const
{
    return radius;
}

bool Ball::isLaunched() const
{
    return launched;
}

bool Ball::isBelow(float limit) const
{
    return getPosition().y > limit;
}
