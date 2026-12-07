#include "LevelLibrary.h"
#include <stdexcept>

int LevelLibrary::getCount()
{
    return static_cast<int>(layouts().size());
}

const std::vector<std::string>& LevelLibrary::getLayout(int index)
{
    if (index < 0 || index >= getCount())
        throw std::out_of_range("Nie ma takiego poziomu");

    return layouts()[index];
}

const std::vector<std::vector<std::string>>& LevelLibrary::layouts()
{
    static const std::vector<std::vector<std::string>> data = {
        {
            "1111111111",
            "1111111111",
            "2222222222",
            "2222222222"
        },
        {
            "3333333333",
            "2222222222",
            "1#111111#1",
            "1111111111",
            "..111111.."
        },
        {
            "#33333333#",
            "3.2.22.2.3",
            "#22222222#",
            "1111##1111",
            "1111111111"
        }
    };
    return data;
}
