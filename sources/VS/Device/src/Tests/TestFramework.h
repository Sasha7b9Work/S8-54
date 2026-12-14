#pragma once

#include <cmath>
#include <string>
#include <vector>


namespace Tests
{
    struct Case
    {
        const char *name;
        void (*func)();
    };

    struct Result
    {
        int passed;
        int failed;
        std::string reportPath;
    };

    std::vector<Case> &Registry();
    void Register(const char *name, void (*func)());
    void Fail(const char *file, int line, const std::string &message);

    Result Run();
}


#define TEST_CASE(name)                                                         \
    static void test_##name();                                                  \
    namespace                                                                   \
    {                                                                           \
        const bool test_registered_##name =                                     \
            (::Tests::Register(#name, test_##name), true);                      \
    }                                                                           \
    static void test_##name()

#define TEST_CHECK(expr)                                                        \
    do                                                                          \
    {                                                                           \
        if (!(expr))                                                            \
        {                                                                       \
            ::Tests::Fail(__FILE__, __LINE__, "TEST_CHECK(" #expr ")");         \
        }                                                                       \
    } while (0)

#define TEST_CHECK_EQ(expected, actual)                                         \
    do                                                                          \
    {                                                                           \
        if (!((expected) == (actual)))                                          \
        {                                                                       \
            ::Tests::Fail(__FILE__, __LINE__,                                   \
                          "TEST_CHECK_EQ(" #expected ", " #actual ")");         \
        }                                                                       \
    } while (0)

#define TEST_CHECK_NEAR(expected, actual, epsilon)                              \
    do                                                                          \
    {                                                                           \
        const double test_expected = (double)(expected);                        \
        const double test_actual = (double)(actual);                            \
        const double test_epsilon = (double)(epsilon);                          \
        if (std::fabs(test_expected - test_actual) > test_epsilon)              \
        {                                                                       \
            ::Tests::Fail(__FILE__, __LINE__,                                   \
                          "TEST_CHECK_NEAR(" #expected ", " #actual ")");       \
        }                                                                       \
    } while (0)

#define TEST_CHECK_STREQ(expected, actual)                                      \
    do                                                                          \
    {                                                                           \
        const std::string test_expected((expected));                            \
        const std::string test_actual((actual));                                \
        if (test_expected != test_actual)                                       \
        {                                                                       \
            ::Tests::Fail(__FILE__, __LINE__,                                   \
                          "TEST_CHECK_STREQ(" #expected ", " #actual ")");      \
        }                                                                       \
    } while (0)