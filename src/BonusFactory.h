#pragma once
#include "Bonus.h"
#include <memory>
#include <random>

enum class BonusType
{
    Widen,
    ExtraLife,
    SlowBall
};

class BonusFactory
{
public:
    BonusFactory(unsigned int seed, float chance);

    std::unique_ptr<Bonus> tryCreate(sf::Vector2f center);
    static std::unique_ptr<Bonus> create(BonusType type, sf::Vector2f position);

private:
    std::mt19937 generator;
    float chance;
};
