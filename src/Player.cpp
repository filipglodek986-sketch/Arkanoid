#include "Player.h"

Player::Player(int lives)
    : score(0), lives(lives)
{
}

void Player::addPoints(int points)
{
    if (points > 0)
        score += points;
}

void Player::loseLife()
{
    if (lives > 0)
        --lives;
}

void Player::addLife()
{
    ++lives;
}

int Player::getScore() const
{
    return score;
}

int Player::getLives() const
{
    return lives;
}

bool Player::isAlive() const
{
    return lives > 0;
}
