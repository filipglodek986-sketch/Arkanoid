#include "Game.h"
#include <exception>
#include <iostream>

int main()
{
    try
    {
        Game game;
        game.run();
    }
    catch (const std::exception& e)
    {
        std::cerr << "Blad: " << e.what() << std::endl;
        return 1;
    }
    return 0;
}
