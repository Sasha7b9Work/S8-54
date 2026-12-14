#include "defines.h"
#include "Tests/TestFramework.h"
#include "Utils/StringUtils.h"

#include <string.h>


TEST_CASE(StringUtils_Int2String)
{
    char buffer[20];

    TEST_CHECK_STREQ(Int2String(7, false, 3, buffer), "007");
    TEST_CHECK_STREQ(Int2String(7, true, 3, buffer), "+007");
    TEST_CHECK_STREQ(Int2String(-42, false, 1, buffer), "-42");
}


TEST_CASE(StringUtils_Hex)
{
    char buffer8[3];
    char buffer16[5];
    char buffer32[9];

    TEST_CHECK_STREQ(Hex8toString(0x1A, buffer8), "1A");
    TEST_CHECK_STREQ(Hex16toString(0x1A2B, buffer16), "1A2B");
    TEST_CHECK_STREQ(Hex32toString(0xDEADBEEF, buffer32, true), "DEADBEEF");
    TEST_CHECK_STREQ(Hex32toString(0xDEADBEEF, buffer32, false), "deadbeef");
}


TEST_CASE(StringUtils_Bin)
{
    char buffer8[9];
    char buffer16[19];

    TEST_CHECK_STREQ(Bin2String(5, buffer8), "00000101");
    TEST_CHECK_STREQ(Bin2String16(0x1234, buffer16), "00010010 00110100");
}


TEST_CASE(StringUtils_BCD)
{
    TEST_CHECK_EQ(BCD2Int(0x1234), 1234);
    TEST_CHECK_EQ(BCD2Int(0x0009), 9);
}


TEST_CASE(StringUtils_String2Int)
{
    int value = 0;

    char value123[] = "123";
    TEST_CHECK(String2Int(value123, &value));
    TEST_CHECK_EQ(value, 123);

    char valueNegative[] = "-45";
    TEST_CHECK(String2Int(valueNegative, &value));
    TEST_CHECK_EQ(value, -45);

    char valuePlus[] = "+45";
    TEST_CHECK(String2Int(valuePlus, &value));
    TEST_CHECK_EQ(value, 45);

    char invalid[] = "12x";
    TEST_CHECK(!String2Int(invalid, &value));

    char empty[] = "";
    TEST_CHECK(!String2Int(empty, &value));
}


TEST_CASE(StringUtils_Equals)
{
    char first[] = "abc";
    char second[] = "abc";
    char different[] = "abd";
    char longer[] = "abcd";

    TEST_CHECK(EqualsStrings(first, second));
    TEST_CHECK(!EqualsStrings(first, different));
    TEST_CHECK(EqualsStrings(first, longer, 3));
    TEST_CHECK(!EqualsStrings(first, different, 3));
}


TEST_CASE(StringUtils_ToUpper)
{
    char text[] = "aBc";

    TEST_CHECK_STREQ(SU::ToUpper(text), "ABC");
    TEST_CHECK_STREQ(text, "ABC");
}