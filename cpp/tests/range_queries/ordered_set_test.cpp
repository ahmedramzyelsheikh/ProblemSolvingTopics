#include <doctest/doctest.h>

#include <algorithm>
#include <iterator>
#include <random>
#include <set>
#include <stdexcept>

#include "range_queries/ordered_set.hpp"

using namespace ps::range_queries;

TEST_CASE("ordered multiset by rank and order statistics") {
    OrderedMultiset set(10);
    for (int x : {5, 1, 5, 9}) set.insert(x);
    CHECK(set.size() == 4);
    CHECK(set.count(5) == 2);
    CHECK(set.count_less(5) == 1);
    CHECK(set.count_in(2, 10) == 3);
    CHECK(set.kth(0) == 1);
    CHECK(set.kth(2) == 5);
    CHECK(set.kth(3) == 9);
    CHECK(set.erase(5));
    CHECK_FALSE(set.erase(4));
    CHECK_THROWS_AS(set.kth(3), std::out_of_range);
    std::mt19937_64 rng(709);
    OrderedMultiset random(200);
    std::multiset<int> reference;
    for (int step = 0; step < 20000; ++step) {
        const int x = static_cast<int>(rng() % 200);
        switch (rng() % 4) {
            case 0:
            case 1:
                random.insert(x);
                reference.insert(x);
                break;
            case 2: {
                const auto it = reference.find(x);
                REQUIRE(random.erase(x) == (it != reference.end()));
                if (it != reference.end()) reference.erase(it);
                break;
            }
            default: {
                REQUIRE(random.count_less(x) == std::distance(reference.begin(), reference.lower_bound(x)));
                REQUIRE(random.count(x) == static_cast<long long>(reference.count(x)));
                if (!reference.empty()) {
                    const auto k = static_cast<long long>(rng() % reference.size());
                    REQUIRE(random.kth(k) == *std::next(reference.begin(), k));
                }
            }
        }
        REQUIRE(random.size() == static_cast<long long>(reference.size()));
    }
}
