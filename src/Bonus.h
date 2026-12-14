#pragma once
#include "Entity.h"

class Paddle;
class Ball;
class Player;

class Bonus : public Entity
{
public:
    explicit Bonus(sf::Vector2f position);

    void update(float dt) override;
    void draw(sf::RenderTarget& target) const override;

    void collect(Paddle& paddle, Ball& ball, Player& player);
    bool isCollected() const;
    bool isBelow(float limit) const;

private:
    virtual void apply(Paddle& paddle, Ball& ball, Player& player) = 0;
    virtual sf::Color getColor() const = 0;

    float fallSpeed;
    bool collected;
};

class WidenBonus : public Bonus
{
public:
    using Bonus::Bonus;

private:
    void apply(Paddle& paddle, Ball& ball, Player& player) override;
    sf::Color getColor() const override;
};

class ExtraLifeBonus : public Bonus
{
public:
    using Bonus::Bonus;

private:
    void apply(Paddle& paddle, Ball& ball, Player& player) override;
    sf::Color getColor() const override;
};

class SlowBallBonus : public Bonus
{
public:
    using Bonus::Bonus;

private:
    void apply(Paddle& paddle, Ball& ball, Player& player) override;
    sf::Color getColor() const override;
};
