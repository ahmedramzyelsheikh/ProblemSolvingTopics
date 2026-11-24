#include <doctest/doctest.h>

#include <algorithm>
#include <random>
#include <stdexcept>
#include <vector>

#include "core_techniques/sweep_line.hpp"

using namespace ps::core_techniques;

namespace {

std::vector<Interval> random_intervals(std::mt19937_64& rng) {
    std::vector<Interval> intervals(rng() % 8);
    for (auto& interval : intervals) {
        interval.start = static_cast<long long>(rng() % 20);
        interval.end = interval.start + static_cast<long long>(rng() % 6);
    }
    return intervals;
}

}

TEST_CASE("maximum overlap treats intervals as half-open") {
    CHECK(max_overlap({{5, 8}, {2, 4}, {3, 9}}) == 2);
    CHECK(max_overlap({{1, 3}, {3, 5}}) == 1);
    CHECK(max_overlap({}) == 0);
    std::mt19937_64 rng(17);
    for (int iteration = 0; iteration < 500; ++iteration) {
        const auto intervals = random_intervals(rng);
        std::size_t expected = 0;
        for (long long t = 0; t < 30; ++t) {
            std::size_t active = 0;
            for (const auto& i : intervals) active += (i.start <= t && t < i.end) ? 1 : 0;
            expected = std::max(expected, active);
        }
        REQUIRE(max_overlap(intervals) == expected);
    }
}

TEST_CASE("covered length of a union of intervals") {
    CHECK(covered_length({{1, 4}, {2, 6}, {8, 10}}) == 7);
    std::mt19937_64 rng(18);
    for (int iteration = 0; iteration < 500; ++iteration) {
        const auto intervals = random_intervals(rng);
        long long expected = 0;
        for (long long t = 0; t < 30; ++t) {
            bool covered = false;
            for (const auto& i : intervals) covered = covered || (i.start <= t && t < i.end);
            expected += covered ? 1 : 0;
        }
        REQUIRE(covered_length(intervals) == expected);
    }
}

TEST_CASE("merge overlapping and touching intervals") {
    CHECK(merge_intervals({{1, 3}, {2, 6}, {8, 10}, {15, 18}}) == std::vector<Interval>{{1, 6}, {8, 10}, {15, 18}});
    CHECK(merge_intervals({{1, 4}, {4, 5}}) == std::vector<Interval>{{1, 5}});
    CHECK(merge_intervals({{5, 7}, {1, 2}}) == std::vector<Interval>{{1, 2}, {5, 7}});
    CHECK(merge_intervals({{1, 10}, {2, 3}}) == std::vector<Interval>{{1, 10}});
}

TEST_CASE("skyline") {
    const std::vector<Building> buildings{{2, 9, 10}, {3, 7, 15}, {5, 12, 12}, {15, 20, 10}, {19, 24, 8}};
    const std::vector<SkylinePoint> expected{{2, 10}, {3, 15}, {7, 12}, {12, 0}, {15, 10}, {20, 8}, {24, 0}};
    CHECK(skyline(buildings) == expected);
    CHECK(skyline({{0, 2, 3}, {2, 5, 3}}) == std::vector<SkylinePoint>{{0, 3}, {5, 0}});
    CHECK(skyline({}).empty());
    CHECK_THROWS_AS(skyline({{3, 3, 1}}), std::invalid_argument);

    std::mt19937_64 rng(19);
    for (int iteration = 0; iteration < 300; ++iteration) {
        std::vector<Building> b(rng() % 6);
        for (auto& x : b) {
            x.left = static_cast<long long>(rng() % 15);
            x.right = x.left + 1 + static_cast<long long>(rng() % 6);
            x.height = 1 + static_cast<long long>(rng() % 5);
        }
        std::vector<SkylinePoint> brute;
        long long previous = 0;
        for (long long t = 0; t <= 25; ++t) {
            long long h = 0;
            for (const auto& x : b)
                if (x.left <= t && t < x.right) h = std::max(h, x.height);
            if (h != previous) brute.push_back({t, h});
            previous = h;
        }
        REQUIRE(skyline(b) == brute);
    }
}
