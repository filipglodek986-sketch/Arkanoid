#pragma once
#include <functional>
#include <string>
#include <vector>

class TestRunner
{
public:
    void add(const std::string& name, std::function<bool()> test);
    int run(const std::string& filter) const;

private:
    struct TestCase
    {
        std::string name;
        std::function<bool()> test;
    };

    std::vector<TestCase> tests;
};
