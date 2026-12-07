#pragma once
#include <string>
#include <vector>

class LevelLibrary
{
public:
    static int getCount();
    static const std::vector<std::string>& getLayout(int index);

private:
    static const std::vector<std::vector<std::string>>& layouts();
};
