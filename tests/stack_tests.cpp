#include "stack.h"
#include <gtest/gtest.h>
#include <stdexcept>
#include <string>

TEST(StackTests, PushAndTop) {
    Stack<int> stack;
    stack.push(42);
    EXPECT_EQ(stack.top(), 42);
}

TEST(StackTests, EmptyAndPopAndSize) {
    Stack<int> stack;
    EXPECT_TRUE(stack.empty());
    stack.push(10);
    stack.push(20);
    EXPECT_EQ(stack.size(), std::size_t{2});
    stack.pop();
    EXPECT_EQ(stack.top(), 10);
}

TEST(StackTests, PushPopSizeAndEmpty) {
    Stack<int> stack;
    stack.push(10);
    stack.push(20);
    stack.push(30);

    EXPECT_EQ(stack.size(), std::size_t{3});
    EXPECT_EQ(stack.top(), 30);

    stack.pop();
    EXPECT_EQ(stack.top(), 20);

    stack.pop();
    stack.pop();
    EXPECT_TRUE(stack.empty());
}

TEST(StackTests, ThrowsOnEmpty) {
    Stack<int> stack;
    EXPECT_THROW(stack.pop(), std::out_of_range);
    EXPECT_THROW(stack.top(), std::out_of_range);
}

TEST(StackTests, WorksWithStdString) {
    Stack<std::string> stack;
    stack.push("Hello");
    stack.push("World!");
    EXPECT_EQ(stack.top(), "World!");
}