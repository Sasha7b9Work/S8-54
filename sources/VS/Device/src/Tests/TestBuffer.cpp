#include "defines.h"
#include "Tests/TestFramework.h"
#include "Utils/Buffer.h"


TEST_CASE(Buffer_Empty)
{
    Buffer buffer;

    TEST_CHECK_EQ(buffer.Size(), 0);
    TEST_CHECK(buffer.data == 0);
}


TEST_CASE(Buffer_AllocateAndFill)
{
    Buffer buffer(8);

    TEST_CHECK_EQ(buffer.Size(), 8);
    TEST_CHECK(buffer.data != 0);

    buffer.Fill(0x5A);
    for (int i = 0; i < buffer.Size(); i++)
    {
        TEST_CHECK_EQ(buffer.data[i], 0x5A);
    }
}


TEST_CASE(Buffer_Realloc)
{
    Buffer buffer(8);
    buffer.Fill(0x11);

    buffer.Realloc(4);

    TEST_CHECK_EQ(buffer.Size(), 4);
    TEST_CHECK(buffer.data != 0);

    buffer.Fill(0x22);
    for (int i = 0; i < buffer.Size(); i++)
    {
        TEST_CHECK_EQ(buffer.data[i], 0x22);
    }
}