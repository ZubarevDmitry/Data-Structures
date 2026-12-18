#include "queue.h"
#include <gtest/gtest.h>
#include <stdexcept>

TEST(QueueTests, PushFrontPopAndSize) {
    Queue<int> queue;
    queue.push(10);
    queue.push(20);
    queue.push(30);

    EXPECT_EQ(queue.size(), std::size_t{3});
    EXPECT_EQ(queue.front(), 10);

    queue.pop();
    EXPECT_EQ(queue.front(), 20);
}

TEST(QueueTests, PreservesFifoOrder) {
    Queue<int> queue;
    queue.push(10);
    queue.push(20);
    queue.push(30);
    queue.pop();

    queue.push(40);
    queue.push(50);

    queue.pop();
    EXPECT_EQ(queue.front(), 30);
    queue.pop();
    EXPECT_EQ(queue.front(), 40);
    queue.pop();
    EXPECT_EQ(queue.front(), 50);
    queue.pop();

    EXPECT_TRUE(queue.empty());
}

TEST(QueueTests, CircularBufferWrapAround) {
    Queue<int> queue;
    queue.push(10);
    queue.push(20);
    queue.push(30);
    queue.push(40);

    queue.pop();
    queue.pop();

    queue.push(50);
    queue.push(60);

    EXPECT_EQ(queue.size(), std::size_t{4});
    EXPECT_EQ(queue.front(), 30);
    queue.pop();
    EXPECT_EQ(queue.front(), 40);
    queue.pop();
    EXPECT_EQ(queue.front(), 50);
    queue.pop();
    EXPECT_EQ(queue.front(), 60);
    queue.pop();

    EXPECT_TRUE(queue.empty());
}

TEST(QueueTests, ResizePreservesOrder) {
    Queue<int> queue;
    queue.push(10);
    queue.push(20);
    queue.push(30);
    queue.push(40);
    queue.pop();
    queue.pop();
    queue.push(50);
    queue.push(60);
    queue.push(70);

    EXPECT_EQ(queue.front(), 30);
    queue.pop();
    EXPECT_EQ(queue.front(), 40);
    queue.pop();
    EXPECT_EQ(queue.front(), 50);
    queue.pop();
    EXPECT_EQ(queue.front(), 60);
    queue.pop();
    EXPECT_EQ(queue.front(), 70);
    queue.pop();

    EXPECT_TRUE(queue.empty());
}

TEST(QueueTests, ThrowsOnEmpty) {
    Queue<int> queue;
    EXPECT_THROW(queue.pop(), std::out_of_range);
    EXPECT_THROW(queue.front(), std::out_of_range);
}

TEST(QueueTests, PushOwnElementOnResize) {
    Queue<int> queue;
    queue.push(10);
    queue.push(20);
    queue.push(30);
    queue.push(40);

    queue.push(queue.front());

    EXPECT_EQ(queue.size(), std::size_t{5});

    EXPECT_EQ(queue.front(), 10);
    queue.pop();
    EXPECT_EQ(queue.front(), 20);
    queue.pop();
    EXPECT_EQ(queue.front(), 30);
    queue.pop();
    EXPECT_EQ(queue.front(), 40);
    queue.pop();
    EXPECT_EQ(queue.front(), 10);
    queue.pop();

    EXPECT_TRUE(queue.empty());
}

TEST(QueueTests, ReuseAfterEmpty) {
    Queue<int> queue;
    queue.push(10);
    queue.pop();

    EXPECT_TRUE(queue.empty());

    queue.push(20);

    EXPECT_EQ(queue.front(), 20);
    EXPECT_EQ(queue.size(), std::size_t{1});
}
