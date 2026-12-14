#include "Bonus.h"
#include "Ball.h"
#include "Config.h"
#include "Paddle.h"
#include "Player.h"

Bonus::Bonus(sf::Vector2f position)
    : Entity(position, {Config::BonusSize, Config::BonusSize}),
      fallSpeed(Config::BonusSpeed),
      collected(false)
{
}

void Bonus::update(float dt)
{
    setPosition(getPosition() + sf::Vector2f(0.f, fallSpeed * dt));
}

void Bonus::draw(sf::RenderTarget& target) const
{
    sf::RectangleShape shape(getSize());
    shape.setPosition(getPosition());
    shape.setFillColor(getColor());
    shape.setOutlineColor(sf::Color::White);
    shape.setOutlineThickness(2.f);
    target.draw(shape);
}

void Bonus::collect(Paddle& paddle, Ball& ball, Player& player)
{
    if (collected)
        return;

    apply(paddle, ball, player);
    collected = true;
}

bool Bonus::isCollected() const
{
    return collected;
}

bool Bonus::isBelow(float limit) const
{
    return getPosition().y > limit;
}

void WidenBonus::apply(Paddle& paddle, Ball&, Player&)
{
    paddle.widen();
}

sf::Color WidenBonus::getColor() const
{
    return sf::Color(70, 160, 255);
}

void ExtraLifeBonus::apply(Paddle&, Ball&, Player& player)
{
    player.addLife();
}

sf::Color ExtraLifeBonus::getColor() const
{
    return sf::Color(230, 60, 120);
}

void SlowBallBonus::apply(Paddle&, Ball& ball, Player&)
{
    ball.changeSpeed(0.75f);
}

sf::Color SlowBallBonus::getColor() const
{
    return sf::Color(120, 220, 120);
}
