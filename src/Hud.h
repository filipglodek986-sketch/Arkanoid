#pragma once
#include "Player.h"
#include <SFML/Graphics.hpp>
#include <string>

class Hud
{
public:
    explicit Hud(const sf::Font& font);

    void update(const Player& player, int level);
    void showMessage(const std::string& message);
    void hideMessage();
    void draw(sf::RenderTarget& target) const;

private:
    sf::RectangleShape background;
    sf::Text infoText;
    sf::Text messageText;
    bool messageVisible;
};
