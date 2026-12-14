#include "BonusFactory.h"
#include "Config.h"

BonusFactory::BonusFactory(unsigned int seed, float chance)
    : generator(seed), chance(chance)
{
}

std::unique_ptr<Bonus> BonusFactory::tryCreate(sf::Vector2f center)
{
    std::uniform_real_distribution<float> chanceDistribution(0.f, 1.f);
    if (chanceDistribution(generator) >= chance)
        return nullptr;

    std::uniform_int_distribution<int> typeDistribution(0, 2);
    BonusType type = static_cast<BonusType>(typeDistribution(generator));
    sf::Vector2f position = center - sf::Vector2f(Config::BonusSize, Config::BonusSize) / 2.f;
    return create(type, position);
}

std::unique_ptr<Bonus> BonusFactory::create(BonusType type, sf::Vector2f position)
{
    switch (type)
    {
    case BonusType::Widen:
        return std::make_unique<WidenBonus>(position);
    case BonusType::ExtraLife:
        return std::make_unique<ExtraLifeBonus>(position);
    case BonusType::SlowBall:
        return std::make_unique<SlowBallBonus>(position);
    }
    return nullptr;
}
