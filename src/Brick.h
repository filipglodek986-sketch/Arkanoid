#pragma once
#include "Entity.h"

class Brick : public Entity
{
public:
    Brick(sf::Vector2f position, sf::Vector2f size, int hitPoints);

    void update(float dt) override;
    void draw(sf::RenderTarget& target) const override;

    virtual void hit();
    virtual bool isBreakable() const;

    bool isDestroyed() const;
    int getHitPoints() const;
    int getPoints() const;

private:
    virtual sf::Color getColor() const;

    int hitPoints;
    int maxHitPoints;
};

class UnbreakableBrick : public Brick
{
public:
    UnbreakableBrick(sf::Vector2f position, sf::Vector2f size);

    void hit() override;
    bool isBreakable() const override;

private:
    sf::Color getColor() const override;
};
