#include <doctest/doctest.h>

#include <random>
#include <stdexcept>
#include <vector>

#include "core_techniques/coordinate_compression.hpp"

using namespace ps::core_techniques;

TEST_CASE("compression keeps the relative order") {
    const std::vector<long long> a{1'000'000'000, -5, 42, -5, 7, 1'000'000'000};
    CHECK(compress(a) == std::vector<std::size_t>{3, 0, 2, 0, 1, 3});
    const CoordinateCompressor c(a);
    CHECK(c.size() == 4);
    CHECK(c.index_of(42) == 2);
    CHECK(c.value_at(2) == 42);
    CHECK(c.count_less(8) == 2);
    CHECK(c.count_less(-100) == 0);
    CHECK_THROWS_AS(c.index_of(8), std::out_of_range);

    std::mt19937_64 rng(15);
    for (int iteration = 0; iteration < 300; ++iteration) {
        std::vector<long long> b(rng() % 20);
        for (auto& x : b) x = static_cast<long long>(rng() % 2'000'001) - 1'000'000;
        const auto ranks = compress(b);
        for (std::size_t i = 0; i < b.size(); ++i)
            for (std::size_t j = 0; j < b.size(); ++j) {
                REQUIRE((b[i] < b[j]) == (ranks[i] < ranks[j]));
                REQUIRE((b[i] == b[j]) == (ranks[i] == ranks[j]));
            }
    }
}

TEST_CASE("area of a union of rectangles") {
    CHECK(union_area({}) == 0);
    CHECK(union_area({{0, 0, 2, 2}, {1, 1, 3, 3}}) == 7);
    CHECK(union_area({{0, 0, 1'000'000'000, 1'000'000'000}, {0, 0, 1, 1}}) == 1'000'000'000'000'000'000LL);
    CHECK_THROWS_AS(union_area({{0, 0, 0, 5}}), std::invalid_argument);
    std::mt19937_64 rng(16);
    for (int iteration = 0; iteration < 300; ++iteration) {
        std::vector<Rectangle> rectangles(rng() % 6);
        std::vector<std::vector<bool>> covered(12, std::vector<bool>(12, false));
        for (auto& r : rectangles) {
            r.x1 = static_cast<long long>(rng() % 11);
            r.x2 = r.x1 + 1 + static_cast<long long>(rng() % static_cast<unsigned long long>(12 - r.x1 - 1 + 1));
            r.y1 = static_cast<long long>(rng() % 11);
            r.y2 = r.y1 + 1 + static_cast<long long>(rng() % static_cast<unsigned long long>(12 - r.y1 - 1 + 1));
            if (r.x2 > 12) r.x2 = 12;
            if (r.y2 > 12) r.y2 = 12;
            for (long long x = r.x1; x < r.x2; ++x)
                for (long long y = r.y1; y < r.y2; ++y) covered[x][y] = true;
        }
        long long expected = 0;
        for (const auto& row : covered)
            for (bool cell : row) expected += cell ? 1 : 0;
        REQUIRE(union_area(rectangles) == expected);
    }
}
