#include "defines.h"
#include "Tests/TestFramework.h"
#include "Settings/Settings.h"

#include <cstdlib>
#include <ctime>
#include <exception>
#include <fstream>
#include <string>
#include <vector>


namespace
{
    struct Failure
    {
        std::string test;
        std::string file;
        int line;
        std::string message;
    };

    std::vector<Failure> failures;
    std::string currentTest;
}


namespace Tests
{
    std::vector<Case> &Registry()
    {
        static std::vector<Case> registry;
        return registry;
    }


    void Register(const char *name, void (*func)())
    {
        Case test = { name, func };
        Registry().push_back(test);
    }


    void Fail(const char *file, int line, const std::string &message)
    {
        Failure failure;
        failure.test = currentTest;
        failure.file = file;
        failure.line = line;
        failure.message = message;
        failures.push_back(failure);
    }


    Result Run()
    {
        failures.clear();

        Result result;
        result.passed = 0;
        result.failed = 0;

        Settings savedSettings = set;

        for (size_t i = 0; i < Registry().size(); i++)
        {
            const Case &test = Registry()[i];
            currentTest = test.name;

            size_t failuresBefore = failures.size();

            try
            {
                test.func();
            }
            catch (const std::exception &e)
            {
                Fail(__FILE__, __LINE__, std::string("exception: ") + e.what());
            }
            catch (...)
            {
                Fail(__FILE__, __LINE__, "unknown exception");
            }

            if (failures.size() == failuresBefore)
            {
                result.passed++;
            }
            else
            {
                result.failed++;
            }
        }

        set = savedSettings;

        const char *tempDir = getenv("TEMP");
        result.reportPath = std::string(tempDir ? tempDir : ".") + "\\S8-54_tests.txt";

        std::ofstream report(result.reportPath.c_str(), std::ios::binary | std::ios::trunc);
        if (report)
        {
            report << "\xEF\xBB\xBF";

            char timeText[64] = { 0 };
            std::time_t now = std::time(0);
            std::tm *local = std::localtime(&now);
            if (local)
            {
                std::strftime(timeText, sizeof(timeText), "%Y-%m-%d %H:%M:%S", local);
            }

            report << "S8-54 Device54 tests\r\n";
            report << "Date: " << timeText << "\r\n";
            report << "Passed: " << result.passed << "\r\n";
            report << "Failed: " << result.failed << "\r\n";
            report << "\r\n";

            for (size_t i = 0; i < failures.size(); i++)
            {
                const Failure &failure = failures[i];
                report << "FAILED: " << failure.test << "\r\n";
                report << "  " << failure.file << ":" << failure.line << "\r\n";
                report << "  " << failure.message << "\r\n";
                report << "\r\n";
            }
        }

        return result;
    }
}