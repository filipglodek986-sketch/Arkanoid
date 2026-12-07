#pragma once
#include "Entity.h"
#include "Paddle.h"

class Ball : public Entity
{
public:
    Ball(sf::Vector2f position, float radius, float speed);

    void update(float dt) override;
    void draw(sf::RenderTarget& target) const override;

    void launch();
    void reset();
    void followPaddle(const Paddle& paddle);

    void bounceFromWalls(const sf::FloatRect& field);
    bool bounceFromPaddle(const Paddle& paddle);
    bool bounceFromRect(const sf::FloatRect& rect);

    void changeSpeed(float factor);
    void setVelocity(sf::Vector2f newVelocity);

    sf::Vector2f getVelocity() const;
    float getSpeed() const;
    float getRadius() const;
    bool isLaunched() const;
    bool isBelow(float limit) const;

private:
    float radius;
    float baseSpeed;
    float speed;
    sf::Vector2f velocity;
    bool launched;
};
