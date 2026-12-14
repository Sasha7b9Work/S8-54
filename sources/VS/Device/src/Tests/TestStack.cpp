#include "defines.h"
#include "Tests/TestFramework.h"
#include "Utils/Stack.h"


TEST_CASE(Stack_Lifo)
{
    Stack<uint> stack(3);

    TEST_CHECK(stack.Empty());

    stack.Push(10);
    stack.Push(20);
    stack.Push(30);

    TEST_CHECK(stack.IsFull());
    TEST_CHECK_EQ(stack.Size(), 3);
    TEST_CHECK_EQ(stack.Pop(), 30u);
    TEST_CHECK_EQ(stack.Pop(), 20u);
    TEST_CHECK_EQ(stack.Pop(), 10u);
    TEST_CHECK(stack.Empty());
    TEST_CHECK_EQ(stack.Pop(), 0u);
}


TEST_CASE(Stack_OverflowSlides)
{
    Stack<uint> stack(2);

    stack.Push(1);
    stack.Push(2);
    stack.Push(3);

    TEST_CHECK_EQ(stack.Size(), 2);
    TEST_CHECK_EQ(stack[0], 2u);
    TEST_CHECK_EQ(stack[1], 3u);
    TEST_CHECK_EQ(stack.Pop(), 3u);
    TEST_CHECK_EQ(stack.Pop(), 2u);
}


TEST_CASE(Stack_Clear)
{
    Stack<uint> stack(4);

    stack.Push(1);
    stack.Push(2);
    stack.Clear();

    TEST_CHECK(stack.Empty());
    TEST_CHECK_EQ(stack.Size(), 0);
}


TEST_CASE(Stack_ConverterToInteger)
{
    ConverterToInteger converter;

    converter.Push('1');
    converter.Push('2');
    converter.Push('3');

    TEST_CHECK(converter.IsInterger());
    TEST_CHECK_EQ(converter.GetValue(), 123);

    converter.Clear();
    TEST_CHECK(!converter.IsInterger());

    converter.Push('a');
    TEST_CHECK(!converter.IsInterger());
    TEST_CHECK_EQ(converter.GetValue(), 49);
}