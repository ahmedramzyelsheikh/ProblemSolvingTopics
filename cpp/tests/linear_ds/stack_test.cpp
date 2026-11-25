#include <doctest/doctest.h>

#include <algorithm>
#include <random>
#include <stdexcept>
#include <string>
#include <vector>

#include "linear_ds/stack.hpp"

using namespace ps::linear_ds;

TEST_CASE("balanced brackets") {
    CHECK(balanced_brackets(""));
    CHECK(balanced_brackets("([]{()})"));
    CHECK(balanced_brackets("a(b)c"));
    CHECK_FALSE(balanced_brackets("(]"));
    CHECK_FALSE(balanced_brackets("(()"));
    CHECK_FALSE(balanced_brackets("())("));
}

TEST_CASE("next greater element") {
    CHECK(next_greater_index({2, 1, 2, 4, 3}) == std::vector<long long>{3, 2, 3, -1, -1});
    std::mt19937_64 rng(72);
    for (int iteration = 0; iteration < 300; ++iteration) {
        std::vector<long long> a(rng() % 20);
        for (auto& x : a) x = static_cast<long long>(rng() % 10);
        std::vector<long long> expected(a.size(), -1);
        for (std::size_t i = 0; i < a.size(); ++i)
            for (std::size_t j = i + 1; j < a.size(); ++j)
                if (a[j] > a[i]) {
                    expected[i] = static_cast<long long>(j);
                    break;
                }
        REQUIRE(next_greater_index(a) == expected);
    }
}

TEST_CASE("largest rectangle in a histogram") {
    CHECK(largest_rectangle({2, 1, 5, 6, 2, 3}) == 10);
    CHECK(largest_rectangle({}) == 0);
    CHECK(largest_rectangle({3, 3, 3}) == 9);
    std::mt19937_64 rng(73);
    for (int iteration = 0; iteration < 300; ++iteration) {
        std::vector<long long> h(rng() % 15);
        for (auto& x : h) x = static_cast<long long>(rng() % 8);
        long long expected = 0;
        for (std::size_t l = 0; l < h.size(); ++l) {
            long long low = h[l];
            for (std::size_t r = l; r < h.size(); ++r) {
                low = std::min(low, h[r]);
                expected = std::max(expected, low * static_cast<long long>(r - l + 1));
            }
        }
        REQUIRE(largest_rectangle(h) == expected);
    }
}

TEST_CASE("sum of subarray minimums by contribution") {
    CHECK(sum_of_subarray_minimums({3, 1, 2, 4}) == 17);
    std::mt19937_64 rng(74);
    for (int iteration = 0; iteration < 300; ++iteration) {
        std::vector<long long> a(rng() % 15);
        for (auto& x : a) x = static_cast<long long>(rng() % 5);
        long long expected = 0;
        for (std::size_t l = 0; l < a.size(); ++l) {
            long long low = a[l];
            for (std::size_t r = l; r < a.size(); ++r) {
                low = std::min(low, a[r]);
                expected += low;
            }
        }
        REQUIRE(sum_of_subarray_minimums(a) == expected);
    }
}

TEST_CASE("reverse Polish notation and infix expressions") {
    CHECK(evaluate_rpn({"2", "1", "+", "3", "*"}) == 9);
    CHECK(evaluate_rpn({"4", "13", "5", "/", "+"}) == 6);
    CHECK(evaluate_rpn({"-7", "2", "/"}) == -3);
    CHECK_THROWS_AS(evaluate_rpn({"1", "+"}), std::invalid_argument);
    CHECK_THROWS_AS(evaluate_rpn({"1", "0", "/"}), std::domain_error);
    CHECK(to_postfix("3 + 4 * 2") == std::vector<std::string>{"3", "4", "2", "*", "+"});
    CHECK(to_postfix("(1 + 2) * (3 - 4)") == std::vector<std::string>{"1", "2", "+", "3", "4", "-", "*"});
    CHECK(evaluate_infix("10 - 4 - 3") == 3);
    CHECK(evaluate_infix("2 * (3 + 4) - 18 / 3") == 8);
    CHECK(evaluate_infix("((42))") == 42);
    CHECK_THROWS_AS(to_postfix("(1 + 2"), std::invalid_argument);
    CHECK_THROWS_AS(to_postfix("1 + * 2"), std::invalid_argument);
    CHECK_THROWS_AS(to_postfix("1 2"), std::invalid_argument);
}

TEST_CASE("min stack") {
    MinStack s;
    CHECK_THROWS_AS(s.min(), std::out_of_range);
    s.push(5);
    s.push(3);
    s.push(7);
    s.push(3);
    CHECK(s.min() == 3);
    s.pop();
    CHECK(s.min() == 3);
    s.pop();
    s.pop();
    CHECK(s.min() == 5);
    CHECK(s.top() == 5);
    std::mt19937_64 rng(75);
    std::vector<long long> reference;
    MinStack t;
    for (int step = 0; step < 5000; ++step) {
        if (reference.empty() || rng() % 3) {
            const auto v = static_cast<long long>(rng() % 100);
            t.push(v);
            reference.push_back(v);
        } else {
            t.pop();
            reference.pop_back();
        }
        if (!reference.empty()) REQUIRE(t.min() == *std::min_element(reference.begin(), reference.end()));
    }
}
