#include <doctest/doctest.h>

#include <algorithm>
#include <functional>
#include <limits>
#include <random>
#include <stdexcept>
#include <string>
#include <vector>

#include "core_techniques/sorting.hpp"

using namespace ps::core_techniques;
using Array = std::vector<long long>;

namespace {

const std::vector<std::pair<std::string, std::function<void(Array&)>>>& all_sorts() {
    static const std::vector<std::pair<std::string, std::function<void(Array&)>>> sorts{
        {"bubble", bubble_sort},
        {"selection", selection_sort},
        {"insertion", insertion_sort},
        {"merge", [](Array& a) { merge_sort(a); }},
        {"quick", [](Array& a) { quick_sort(a); }},
        {"heap", heap_sort},
        {"counting", counting_sort},
        {"radix", radix_sort},
    };
    return sorts;
}

long long brute_inversions(const Array& a) {
    long long count = 0;
    for (std::size_t i = 0; i < a.size(); ++i)
        for (std::size_t j = i + 1; j < a.size(); ++j)
            if (a[i] > a[j]) ++count;
    return count;
}

}

TEST_CASE("every sort handles the edge cases") {
    const std::vector<Array> cases{
        {}, {42}, {2, 1}, {1, 2, 3, 4, 5}, {5, 4, 3, 2, 1}, {7, 7, 7, 7}, {3, -1, 0, -1, 3, 2},
    };
    for (const auto& [name, sort] : all_sorts()) {
        for (const auto& input : cases) {
            Array actual = input;
            Array expected = input;
            sort(actual);
            std::sort(expected.begin(), expected.end());
            CHECK_MESSAGE(actual == expected, name);
        }
    }
}

TEST_CASE("every sort matches std::sort on random arrays") {
    std::mt19937_64 rng(11);
    for (int iteration = 0; iteration < 300; ++iteration) {
        const int n = static_cast<int>(rng() % 60);
        const long long span = iteration % 2 == 0 ? 10 : 1'000'000;
        Array input(n);
        for (auto& x : input) x = static_cast<long long>(rng() % (2 * span + 1)) - span;
        Array expected = input;
        std::sort(expected.begin(), expected.end());
        for (const auto& [name, sort] : all_sorts()) {
            Array actual = input;
            sort(actual);
            REQUIRE_MESSAGE(actual == expected, name);
        }
    }
}

TEST_CASE("radix sort handles the full 64-bit range") {
    constexpr long long kMin = std::numeric_limits<long long>::min();
    constexpr long long kMax = std::numeric_limits<long long>::max();
    Array a{kMax, -1, 0, kMin, 1, kMin + 1, kMax - 1};
    radix_sort(a);
    CHECK(a == Array{kMin, kMin + 1, -1, 0, 1, kMax - 1, kMax});
}

TEST_CASE("counting sort rejects a huge value range") {
    Array a{0, 1'000'000'000'000LL};
    CHECK_THROWS_AS(counting_sort(a), std::length_error);
}

TEST_CASE("fast sorts handle large and adversarial inputs") {
    Array sorted(200000);
    for (std::size_t i = 0; i < sorted.size(); ++i) sorted[i] = static_cast<long long>(i);
    Array equal(200000, 5);
    for (const Array& input : {sorted, equal}) {
        Array a = input;
        quick_sort(a);
        CHECK(std::is_sorted(a.begin(), a.end()));
        a = input;
        heap_sort(a);
        CHECK(std::is_sorted(a.begin(), a.end()));
        a = input;
        merge_sort(a);
        CHECK(std::is_sorted(a.begin(), a.end()));
    }
}

TEST_CASE("merge sort counts inversions") {
    CHECK(count_inversions({2, 4, 1, 3, 5}) == 3);
    CHECK(count_inversions({5, 4, 3, 2, 1}) == 10);
    CHECK(count_inversions({1, 1, 1}) == 0);
    Array descending(100000);
    for (std::size_t i = 0; i < descending.size(); ++i) descending[i] = static_cast<long long>(descending.size() - i);
    CHECK(count_inversions(descending) == 100000LL * 99999 / 2);
    std::mt19937_64 rng(5);
    for (int iteration = 0; iteration < 200; ++iteration) {
        Array a(rng() % 40);
        for (auto& x : a) x = static_cast<long long>(rng() % 10);
        REQUIRE(count_inversions(a) == brute_inversions(a));
    }
}

TEST_CASE("quickselect returns the k-th smallest element") {
    std::mt19937_64 rng(9);
    for (int iteration = 0; iteration < 200; ++iteration) {
        Array a(1 + rng() % 50);
        for (auto& x : a) x = static_cast<long long>(rng() % 20) - 10;
        Array sorted = a;
        std::sort(sorted.begin(), sorted.end());
        const std::size_t k = rng() % a.size();
        REQUIRE(quickselect(a, k) == sorted[k]);
        REQUIRE(a[k] == sorted[k]);
    }
    Array a{1, 2};
    CHECK_THROWS_AS(quickselect(a, 2), std::out_of_range);
}
