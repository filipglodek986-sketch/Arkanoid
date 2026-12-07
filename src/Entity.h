#pragma once
#include <SFML/Graphics.hpp>

class Entity
{
public:
    Entity(sf::Vector2f position, sf::Vector2f size);
    virtual ~Entity() = default;

    virtual void update(float dt) = 0;
    virtual void draw(sf::RenderTarget& target) const = 0;

    sf::Vector2f getPosition() const;
    sf::Vector2f getSize() const;
    sf::Vector2f getCenter() const;
    sf::FloatRect getBounds() const;
    void setPosition(sf::Vector2f newPosition);

protected:
    void setSize(sf::Vector2f newSize);

private:
    sf::Vector2f position;
    sf::Vector2f size;
};
