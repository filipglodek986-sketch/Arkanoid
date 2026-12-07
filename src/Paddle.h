#pragma once
#include "Entity.h"

class Paddle : public Entity
{
public:
    Paddle(sf::Vector2f position, sf::Vector2f size, float speed, float fieldWidth);

    void setDirection(int newDirection);
    void update(float dt) override;
    void draw(sf::RenderTarget& target) const override;

private:
    void keepInsideField();

    float speed;
    float fieldWidth;
    int direction;
};
