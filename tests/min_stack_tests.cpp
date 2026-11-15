#include "min_stack.h"
#include <gtest/gtest.h>
#include <stdexcept>

TEST(MinStackTests, PushTopMinAndPopUpdatesMin) {
    MinStack<int> min_stack;
    min_stack.push(5);
    min_stack.push(3);
    min_stack.push(7);
    min_stack.push(2);
    min_stack.push(4);

    EXPECT_EQ(min_stack.top(), 4);
    EXPECT_EQ(min_stack.min(), 2);

    min_stack.pop();
    EXPECT_EQ(min_stack.top(), 2);
    EXPECT_EQ(min_stack.min(), 2);

    min_stack.pop();
    EXPECT_EQ(min_stack.top(), 7);
    EXPECT_EQ(min_stack.min(), 3);

    min_stack.pop();
    min_stack.pop();
    EXPECT_EQ(min_stack.top(), 5);
    EXPECT_EQ(min_stack.min(), 5);

    min_stack.pop();
    EXPECT_TRUE(min_stack.empty());
}

TEST(MinStackTests, ThrowsOnEmpty) {
    MinStack<int> min_stack;
    EXPECT_THROW(min_stack.top(), std::out_of_range);
    EXPECT_THROW(min_stack.min(), std::out_of_range);
    EXPECT_THROW(min_stack.pop(), std::out_of_range);
}

TEST(MinStackTests, HandlesDuplicateMinimums) {
    MinStack<int> min_stack;
    min_stack.push(3);
    min_stack.push(3);
    min_stack.push(5);

    min_stack.pop();
    EXPECT_EQ(min_stack.min(), 3);

    min_stack.pop();
    EXPECT_EQ(min_stack.min(), 3);

    min_stack.pop();
    EXPECT_TRUE(min_stack.empty());
}