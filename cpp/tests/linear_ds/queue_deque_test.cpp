#include <doctest/doctest.h>

#include <algorithm>
#include <deque>
#include <list>
#include <random>
#include <stdexcept>
#include <vector>

#include "linear_ds/queue_deque.hpp"

using namespace ps::linear_ds;

TEST_CASE("ring deque matches std::deque under random operations") {
    std::mt19937_64 rng(81);
    RingDeque<long long> mine;
    std::deque<long long> reference;
    for (int step = 0; step < 50000; ++step) {
        const auto op = rng() % 6;
        const auto value = static_cast<long long>(rng() % 1000);
        if (op == 0 || reference.empty()) {
            mine.push_back(value);
            reference.push_back(value);
        } else if (op == 1) {
            mine.push_front(value);
            reference.push_front(value);
        } else if (op == 2) {
            REQUIRE(mine.pop_front() == reference.front());
            reference.pop_front();
        } else if (op == 3) {
            REQUIRE(mine.pop_back() == reference.back());
            reference.pop_back();
        } else {
            REQUIRE(mine.front() == reference.front());
            REQUIRE(mine.back() == reference.back());
            const auto index = rng() % reference.size();
            REQUIRE(mine[index] == reference[index]);
        }
        REQUIRE(mine.size() == reference.size());
    }
    RingDeque<int> empty;
    CHECK_THROWS_AS(empty.pop_front(), std::out_of_range);
    CHECK_THROWS_AS(empty.back(), std::out_of_range);
}

TEST_CASE("queue from two stacks moves each element at most once") {
    QueueFromStacks<int> q;
    std::deque<int> reference;
    std::mt19937_64 rng(82);
    for (int step = 0; step < 100000; ++step) {
        if (reference.empty() || rng() % 2) {
            q.push(step);
            reference.push_back(step);
        } else {
            REQUIRE(q.front() == reference.front());
            REQUIRE(q.pop() == reference.front());
            reference.pop_front();
        }
    }
    CHECK(q.transfers() <= 100000);
    QueueFromStacks<int> empty;
    CHECK_THROWS_AS(empty.pop(), std::out_of_range);
}

TEST_CASE("min queue") {
    MinQueue q;
    std::deque<long long> reference;
    std::mt19937_64 rng(83);
    for (int step = 0; step < 20000; ++step) {
        if (reference.empty() || rng() % 3) {
            const auto v = static_cast<long long>(rng() % 1000);
            q.push(v);
            reference.push_back(v);
        } else {
            REQUIRE(q.pop() == reference.front());
            reference.pop_front();
        }
        if (!reference.empty()) REQUIRE(q.min() == *std::min_element(reference.begin(), reference.end()));
    }
    MinQueue empty;
    CHECK_THROWS_AS(empty.min(), std::out_of_range);
}

TEST_CASE("Josephus elimination order") {
    CHECK(josephus_order(7, 2) == std::vector<int>{2, 4, 6, 1, 5, 3, 7});
    CHECK(josephus_order(5, 3) == std::vector<int>{3, 1, 5, 2, 4});
    CHECK(josephus_order(0, 3).empty());
    for (int n = 1; n <= 20; ++n) {
        for (int k = 1; k <= 7; ++k) {
            std::list<int> circle;
            for (int i = 1; i <= n; ++i) circle.push_back(i);
            std::vector<int> expected;
            auto it = circle.begin();
            while (!circle.empty()) {
                for (int s = 1; s < k; ++s) {
                    ++it;
                    if (it == circle.end()) it = circle.begin();
                }
                expected.push_back(*it);
                it = circle.erase(it);
                if (it == circle.end()) it = circle.begin();
            }
            REQUIRE(josephus_order(n, k) == expected);
        }
    }
}
