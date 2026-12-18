#include "forward_list.h"
#include <gtest/gtest.h>
#include <stdexcept>
#include <string>
#include <vector>
#include <sstream>
#include <type_traits>
#include <utility>

TEST(ForwardListTests, EmptyList) {
    ForwardList<int> list;

    EXPECT_TRUE(list.empty());
    EXPECT_EQ(list.size(), std::size_t{0});
    EXPECT_EQ(list.begin(), list.end());
}

TEST(ForwardListTests, FillConstructor) {
    ForwardList<int> list(3, 10);

    EXPECT_EQ(list.size(), std::size_t{3});
    EXPECT_EQ(list.front(), 10);
}

TEST(ForwardListTests, PushFrontAndPopFront) {
    ForwardList<int> list;
    list.push_front(10);
    list.push_front(20);
    list.push_front(30);

    EXPECT_EQ(list.size(), std::size_t{3});
    EXPECT_EQ(list.front(), 30);

    list.pop_front();
    EXPECT_EQ(list.front(), 20);

    list.pop_front();
    EXPECT_EQ(list.front(), 10);

    list.pop_front();
    EXPECT_TRUE(list.empty());
}

TEST(ForwardListTests, ThrowsOnEmpty) {
    ForwardList<int> list;

    EXPECT_THROW(list.front(), std::out_of_range);
    EXPECT_THROW(list.pop_front(), std::out_of_range);
}

TEST(ForwardListTests, ClearAndReuse) {
    ForwardList<int> list(5, 10);
    list.clear();

    EXPECT_TRUE(list.empty());
    EXPECT_EQ(list.size(), std::size_t{0});

    list.push_front(20);

    EXPECT_EQ(list.front(), 20);
    EXPECT_EQ(list.size(), std::size_t{1});
}

TEST(ForwardListTests, InsertAfter) {
    ForwardList<int> list;
    list.push_front(30);
    list.push_front(10);

    auto it = list.insert_after(list.begin(), 20);

    EXPECT_EQ(*it, 20);
    EXPECT_EQ(list.size(), std::size_t{3});
    EXPECT_EQ(std::vector<int>(list.begin(), list.end()),
              (std::vector<int>{10, 20, 30}));
}

TEST(ForwardListTests, EraseAfter) {
    ForwardList<int> list;
    list.push_front(30);
    list.push_front(20);
    list.push_front(10);

    auto it = list.erase_after(list.begin());

    EXPECT_EQ(*it, 30);
    EXPECT_EQ(list.size(), std::size_t{2});
    EXPECT_EQ(std::vector<int>(list.begin(), list.end()),
              (std::vector<int>{10, 30}));
}

TEST(ForwardListTests, InvalidIteratorPosition) {
    ForwardList<int> list;
    list.push_front(10);

    EXPECT_THROW(list.insert_after(list.end(), 20), std::out_of_range);
    EXPECT_THROW(list.erase_after(list.end()), std::out_of_range);
    EXPECT_THROW(list.erase_after(list.begin()), std::out_of_range);
}

TEST(ForwardListTests, Iterator) {
    ForwardList<int> list;
    list.push_front(30);
    list.push_front(20);
    list.push_front(10);

    auto it = list.begin();

    EXPECT_EQ(*it, 10);
    EXPECT_EQ(*it++, 10);
    EXPECT_EQ(*it, 20);
    EXPECT_EQ(*++it, 30);

    ++it;
    EXPECT_EQ(it, list.end());
}

TEST(ForwardListTests, ConstIterator) {
    ForwardList<int> list;
    list.push_front(20);
    list.push_front(10);

    const ForwardList<int>& const_list = list;

    static_assert(std::is_same_v<decltype(*const_list.begin()), const int&>);

    EXPECT_EQ(std::vector<int>(const_list.begin(), const_list.end()),
              (std::vector<int>{10, 20}));
}

TEST(ForwardListTests, CopyConstructor) {
    ForwardList<int> list;
    list.push_front(20);
    list.push_front(10);

    ForwardList<int> copy(list);
    copy.front() = 50;

    EXPECT_EQ(list.front(), 10);
    EXPECT_EQ(copy.front(), 50);
    EXPECT_EQ(copy.size(), std::size_t{2});
}

TEST(ForwardListTests, CopyAssignment) {
    ForwardList<int> first(3, 10);
    ForwardList<int> second(2, 20);

    second = first;
    second.front() = 30;

    EXPECT_EQ(first.front(), 10);
    EXPECT_EQ(second.front(), 30);
    EXPECT_EQ(second.size(), std::size_t{3});
}

TEST(ForwardListTests, MoveConstructorAndAssignment) {
    ForwardList<int> first(3, 10);
    ForwardList<int> second(std::move(first));

    EXPECT_TRUE(first.empty());
    EXPECT_EQ(second.size(), std::size_t{3});

    ForwardList<int> third;
    third = std::move(second);

    EXPECT_TRUE(second.empty());
    EXPECT_EQ(third.size(), std::size_t{3});
    EXPECT_EQ(third.front(), 10);
}

TEST(ForwardListTests, WorksWithStdString) {
    ForwardList<std::string> list;
    list.push_front("World!");
    list.push_front("Hello");

    EXPECT_EQ(list.front(), "Hello");

    list.pop_front();

    EXPECT_EQ(list.front(), "World!");
}

TEST(ForwardListTests, OutputOperator) {
    ForwardList<int> list;
    list.push_front(30);
    list.push_front(20);
    list.push_front(10);

    std::ostringstream out;
    out << list;

    EXPECT_EQ(out.str(), "10 20 30 ");
}

TEST(ForwardListTests, RemoveMiddleFromEmptyList) {
    ForwardList<int> list;
    list.remove_middle();

    EXPECT_TRUE(list.empty());
}

TEST(ForwardListTests, RemoveMiddleFromSingleElementList) {
    ForwardList<int> list;
    list.push_front(10);
    list.remove_middle();

    EXPECT_TRUE(list.empty());
}

TEST(ForwardListTests, RemoveMiddleFromTwoElementList) {
    ForwardList<int> list;
    list.push_front(20);
    list.push_front(10);
    list.remove_middle();

    EXPECT_TRUE(list.empty());
}

TEST(ForwardListTests, RemoveMiddleOddSize) {
    ForwardList<int> list;

    for (int i = 5; i >= 1; i--) {
        list.push_front(i);
    }

    list.remove_middle();

    EXPECT_EQ(list.size(), std::size_t{4});
    EXPECT_EQ(std::vector<int>(list.begin(), list.end()),
              (std::vector<int>{1, 2, 4, 5}));
}

TEST(ForwardListTests, RemoveMiddleEvenSize) {
    ForwardList<int> list;

    for (int i = 6; i >= 1; i--) {
        list.push_front(i);
    }

    list.remove_middle();

    EXPECT_EQ(list.size(), std::size_t{4});
    EXPECT_EQ(std::vector<int>(list.begin(), list.end()),
              (std::vector<int>{1, 2, 5, 6}));
}

TEST(ForwardListTests, RepeatedMiddleRemoval) {
    ForwardList<int> list;

    for (int i = 5; i >= 1; i--) {
        list.push_front(i);
    }

    list.remove_middle();

    EXPECT_EQ(std::vector<int>(list.begin(), list.end()),
              (std::vector<int>{1, 2, 4, 5}));

    list.remove_middle();

    EXPECT_EQ(std::vector<int>(list.begin(), list.end()),
              (std::vector<int>{1, 5}));

    list.remove_middle();

    EXPECT_TRUE(list.empty());
}
