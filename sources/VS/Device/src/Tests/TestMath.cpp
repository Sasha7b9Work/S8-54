#include "defines.h"
#include "Tests/TestFramework.h"
#include "Utils/Math.h"

#include <string.h>


TEST_CASE(Math_RangeAndBits)
{
    TEST_CHECK(IntInRange(5, 1, 5));
    TEST_CHECK(!IntInRange(0, 1, 5));
    TEST_CHECK(!IntInRange(6, 1, 5));

    TEST_CHECK_EQ(LowSignedBit(0), -1);
    TEST_CHECK_EQ(LowSignedBit(1), 0);
    TEST_CHECK_EQ(LowSignedBit(8), 3);
}


TEST_CASE(Math_FloatHelpers)
{
    TEST_CHECK_NEAR(MaxFloat(1.0f, 2.0f, 3.0f), 3.0f, 1e-6);
    TEST_CHECK(FloatsIsEquals(100.0f, 101.0f, 0.02f));
    TEST_CHECK(!FloatsIsEquals(100.0f, 110.0f, 0.05f));
    TEST_CHECK_EQ(Math::MinFrom2Int(3, 7), 3);
}


TEST_CASE(Math_DigitsAndRounding)
{
    TEST_CHECK_EQ(Math::DigitsInIntPart(0.0f), 1);
    TEST_CHECK_EQ(Math::DigitsInIntPart(9.9f), 1);
    TEST_CHECK_EQ(Math::DigitsInIntPart(10.0f), 2);
    TEST_CHECK_EQ(Math::DigitsInIntPart(999.0f), 3);

    TEST_CHECK_NEAR(Math::RoundFloat(12.3456f, 4), 12.35f, 0.0001);
    TEST_CHECK_NEAR(Math::RoundFloat(-12.3456f, 4), -12.35f, 0.0001);
}


TEST_CASE(Math_Filter)
{
    const uint8 data[] = { 10, 20, 30 };

    TEST_CHECK_EQ(Math::CalculateFiltr(data, 1, 3, 1), 20);
    TEST_CHECK_EQ(Math::CalculateFiltr(data, 1, 3, 3), 22);
}


TEST_CASE(Math_MinMaxArray)
{
    const uint8 data[] = { 10, 20, 30, 40 };

    TEST_CHECK_EQ(Math::MaxFromArray(data, 0, 3), 40);
    TEST_CHECK_EQ(Math::MinFromArray(data, 0, 3), 10);
}


TEST_CASE(Math_Intersection)
{
    TEST_CHECK_NEAR(Math::GetIntersectionWithHorizontalLine(0, 0, 10, 10, 5), 5.0f, 1e-6);
    TEST_CHECK_NEAR(Math::GetIntersectionWithHorizontalLine(0, 0, 10, 10, 0), 0.0f, 1e-6);
    TEST_CHECK_NEAR(Math::GetIntersectionWithHorizontalLine(0, 5, 10, 5, 7), 10.0f, 1e-6);
}