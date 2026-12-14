#include "defines.h"
#include "Tests/TestFramework.h"
#include "Utils/String.h"


TEST_CASE(String_Default)
{
    String text;

    TEST_CHECK(text.c_str() != 0);
    TEST_CHECK_EQ(text.Size(), 0);
}


TEST_CASE(String_CharConstructor)
{
    String text('Z');

    TEST_CHECK_EQ(text.Size(), 1);
    TEST_CHECK_STREQ(text.c_str(), "Z");
}


TEST_CASE(String_Format)
{
    String text("ab%d", 12);

    TEST_CHECK_STREQ(text.c_str(), "ab12");
}


TEST_CASE(String_AppendAndCopy)
{
    String text;

    text.Append("abc");
    text.Append('d');

    TEST_CHECK_STREQ(text.c_str(), "abcd");

    String copy(text);
    TEST_CHECK_STREQ(copy.c_str(), "abcd");

    copy.Append("ef");
    TEST_CHECK_STREQ(copy.c_str(), "abcdef");
    TEST_CHECK_STREQ(text.c_str(), "abcd");
}


TEST_CASE(String_Remove)
{
    String text("abcdef");

    text.RemoveFromEnd();
    TEST_CHECK_STREQ(text.c_str(), "abcde");

    text.RemoveFromBegin(2);
    TEST_CHECK_STREQ(text.c_str(), "cde");
}


TEST_CASE(String_RemoveAll)
{
    String text("abc");

    text.RemoveFromBegin(3);

    TEST_CHECK_EQ(text.Size(), 0);
    TEST_CHECK_STREQ(text.c_str(), "");
}