#include "Entity.h"

Entity::Entity(sf::Vector2f position, sf::Vector2f size)
    : position(position), size(size)
{
}

sf::Vector2f Entity::getPosition() const
{
    return position;
}

sf::Vector2f Entity::getSize() const
{
    return size;
}

sf::Vector2f Entity::getCenter() const
{
    return position + size / 2.f;
}

sf::FloatRect Entity::getBounds() const
{
    return sf::FloatRect(position, size);
}

void Entity::setPosition(sf::Vector2f newPosition)
{
    position = newPosition;
}

void Entity::setSize(sf::Vector2f newSize)
{
    size = newSize;
}
