#include "TestRunner.h"
#include <exception>
#include <iostream>

void TestRunner::add(const std::string& name, std::function<bool()> test)
{
    tests.push_back({name, test});
}

int TestRunner::run(const std::string& filter) const
{
    int passed = 0;
    int failed = 0;

    for (const TestCase& testCase : tests)
    {
        if (!filter.empty() && testCase.name.find(filter) == std::string::npos)
            continue;

        bool ok = false;
        try
        {
            ok = testCase.test();
        }
        catch (const std::exception& e)
        {
            std::cout << "  wyjatek: " << e.what() << std::endl;
        }

        std::cout << (ok ? "[ OK ] " : "[FAIL] ") << testCase.name << std::endl;
        if (ok)
            ++passed;
        else
            ++failed;
    }

    std::cout << std::endl << "Zaliczone: " << passed << ", niezaliczone: " << failed << std::endl;
    return failed;
}
