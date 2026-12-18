#include "min_stack.h"
#include <gtest/gtest.h>
#include <stdexcept>
#include <type_traits>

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

TEST(MinStackTests, PushOwnElement) {
    MinStack<int> min_stack;
    min_stack.push(5);
    min_stack.push(min_stack.top());
    min_stack.push(min_stack.min());

    EXPECT_EQ(min_stack.top(), 5);
    EXPECT_EQ(min_stack.min(), 5);

    min_stack.pop();
    EXPECT_EQ(min_stack.min(), 5);

    min_stack.pop();
    EXPECT_EQ(min_stack.min(), 5);

    min_stack.pop();
    EXPECT_TRUE(min_stack.empty());
}

TEST(MinStackTests, ConstAccess) {
    MinStack<int> min_stack;
    min_stack.push(5);
    min_stack.push(3);
    min_stack.push(7);

    static_assert(std::is_same_v<decltype(min_stack.top()), const int&>);
    static_assert(std::is_same_v<decltype(min_stack.min()), const int&>);

    const MinStack<int>& const_min_stack = min_stack;

    EXPECT_EQ(const_min_stack.top(), 7);
    EXPECT_EQ(const_min_stack.min(), 3);
}
