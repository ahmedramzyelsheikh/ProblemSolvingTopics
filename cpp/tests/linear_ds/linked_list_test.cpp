#include <doctest/doctest.h>

#include <algorithm>
#include <random>
#include <stdexcept>
#include <vector>

#include "linear_ds/linked_list.hpp"

using namespace ps::linear_ds;
using Values = std::vector<long long>;

TEST_CASE("reverse, middle and merge") {
    NodePool pool;
    CHECK(to_vector(reverse(pool.from_vector({1, 2, 3, 4}))) == Values{4, 3, 2, 1});
    CHECK(reverse(nullptr) == nullptr);
    CHECK(middle(pool.from_vector({1, 2, 3, 4, 5}))->value == 3);
    CHECK(middle(pool.from_vector({1, 2, 3, 4}))->value == 3);
    CHECK(to_vector(merge_sorted(pool.from_vector({1, 3, 5}), pool.from_vector({2, 3, 6, 7}))) == Values{1, 2, 3, 3, 5, 6, 7});
    std::mt19937_64 rng(91);
    for (int iteration = 0; iteration < 300; ++iteration) {
        Values a(rng() % 10);
        Values b(rng() % 10);
        for (auto& x : a) x = static_cast<long long>(rng() % 20);
        for (auto& x : b) x = static_cast<long long>(rng() % 20);
        std::sort(a.begin(), a.end());
        std::sort(b.begin(), b.end());
        Values expected = a;
        expected.insert(expected.end(), b.begin(), b.end());
        std::sort(expected.begin(), expected.end());
        REQUIRE(to_vector(merge_sorted(pool.from_vector(a), pool.from_vector(b))) == expected);
        Values reversed = a;
        std::reverse(reversed.begin(), reversed.end());
        REQUIRE(to_vector(reverse(pool.from_vector(a))) == reversed);
    }
}

TEST_CASE("remove the n-th node from the end") {
    NodePool pool;
    CHECK(to_vector(remove_nth_from_end(pool.from_vector({1, 2, 3, 4, 5}), 2)) == Values{1, 2, 3, 5});
    CHECK(to_vector(remove_nth_from_end(pool.from_vector({1}), 1)).empty());
    CHECK(to_vector(remove_nth_from_end(pool.from_vector({1, 2}), 2)) == Values{2});
    CHECK_THROWS_AS(remove_nth_from_end(pool.from_vector({1, 2}), 3), std::out_of_range);
    CHECK_THROWS_AS(remove_nth_from_end(pool.from_vector({1, 2}), 0), std::out_of_range);
}

TEST_CASE("Floyd's cycle detection finds the start of the cycle") {
    NodePool pool;
    for (std::size_t length = 1; length <= 12; ++length) {
        for (std::size_t entry = 0; entry <= length; ++entry) {
            Values values(length);
            for (std::size_t i = 0; i < length; ++i) values[i] = static_cast<long long>(i);
            ListNode* head = pool.from_vector(values);
            std::vector<ListNode*> nodes;
            for (ListNode* node = head; node != nullptr; node = node->next) nodes.push_back(node);
            if (entry < length) nodes.back()->next = nodes[entry];
            ListNode* start = cycle_start(head);
            if (entry < length) {
                REQUIRE(start == nodes[entry]);
                REQUIRE(has_cycle(head));
            } else {
                REQUIRE(start == nullptr);
                REQUIRE_FALSE(has_cycle(head));
            }
        }
    }
}

TEST_CASE("find the duplicate number with Floyd on indices") {
    CHECK(find_duplicate({1, 3, 4, 2, 2}) == 2);
    CHECK(find_duplicate({3, 1, 3, 4, 2}) == 3);
    CHECK(find_duplicate({2, 2, 2, 2}) == 2);
    std::mt19937_64 rng(92);
    for (int iteration = 0; iteration < 300; ++iteration) {
        const std::size_t n = 1 + rng() % 30;
        Values nums(n + 1);
        for (std::size_t i = 0; i < n; ++i) nums[i] = static_cast<long long>(i + 1);
        const auto duplicate = static_cast<long long>(1 + rng() % n);
        nums[n] = duplicate;
        const std::size_t copies = rng() % n;
        for (std::size_t c = 0; c < copies; ++c) {
            const auto position = rng() % n;
            if (nums[position] != duplicate) nums[position] = duplicate;
        }
        std::shuffle(nums.begin(), nums.end(), rng);
        REQUIRE(find_duplicate(nums) == duplicate);
    }
}

TEST_CASE("doubly linked list with a sentinel") {
    DoublyLinkedList list;
    auto* b = list.push_back(2);
    list.push_back(3);
    auto* a = list.push_front(1);
    CHECK(list.to_vector() == Values{1, 2, 3});
    CHECK(list.to_vector_backwards() == Values{3, 2, 1});
    list.erase(b);
    CHECK(list.to_vector() == Values{1, 3});
    list.move_to_front(list.back());
    CHECK(list.to_vector() == Values{3, 1});
    list.erase(a);
    CHECK(list.size() == 1);
    CHECK(list.front()->value == 3);
    list.erase(list.front());
    CHECK(list.size() == 0);
    CHECK(list.front() == nullptr);
    CHECK(list.to_vector().empty());
}
