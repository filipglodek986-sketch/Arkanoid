#include "Hud.h"
#include "Config.h"

Hud::Hud(const sf::Font& font)
    : background({Config::Width, Config::HudHeight}),
      infoText(font, "", 20),
      messageText(font, "", 32),
      messageVisible(false)
{
    background.setFillColor(sf::Color(40, 40, 60));
    infoText.setFillColor(sf::Color::White);
    infoText.setPosition({10.f, 8.f});
    messageText.setFillColor(sf::Color::Yellow);
}

void Hud::update(const Player& player, int level)
{
    infoText.setString("Punkty: " + std::to_string(player.getScore()) +
                       "    Zycia: " + std::to_string(player.getLives()) +
                       "    Poziom: " + std::to_string(level));
}

void Hud::showMessage(const std::string& message)
{
    messageText.setString(message);
    sf::FloatRect bounds = messageText.getLocalBounds();
    messageText.setOrigin(bounds.position + bounds.size / 2.f);
    messageText.setPosition({Config::Width / 2.f, Config::Height / 2.f + 60.f});
    messageVisible = true;
}

void Hud::hideMessage()
{
    messageVisible = false;
}

void Hud::draw(sf::RenderTarget& target) const
{
    target.draw(background);
    target.draw(infoText);
    if (messageVisible)
        target.draw(messageText);
}
