#include <doctest/doctest.h>

#include <random>
#include <stdexcept>
#include <vector>

#include "dynamic_programming/sos_dp.hpp"

using namespace ps::dp;

TEST_CASE("sums over subsets and supersets, and their inverse") {
    std::vector<long long> small{1, 2, 3, 4};
    sum_over_subsets(small);
    CHECK(small == std::vector<long long>{1, 3, 4, 10});
    subset_mobius(small);
    CHECK(small == std::vector<long long>{1, 2, 3, 4});
    CHECK_THROWS_AS(sum_over_subsets(small = {1, 2, 3}), std::invalid_argument);
    const auto counts = bit_problem({3, 7, 2, 9, 2}, 4);
    CHECK(counts.subsets == std::vector<long long>{3, 4, 2, 1, 2});
    CHECK(counts.supersets == std::vector<long long>{2, 1, 4, 1, 4});
    CHECK(counts.intersecting == std::vector<long long>{5, 5, 4, 3, 4});
    std::mt19937_64 rng(1002);
    for (int iteration = 0; iteration < 100; ++iteration) {
        const int bits = static_cast<int>(rng() % 7);
        const std::size_t size = std::size_t{1} << bits;
        std::vector<long long> f(size);
        for (auto& x : f) x = static_cast<long long>(rng() % 100) - 50;
        auto below = f;
        auto above = f;
        sum_over_subsets(below);
        sum_over_supersets(above);
        for (std::size_t mask = 0; mask < size; ++mask) {
            long long sub = 0;
            long long sup = 0;
            for (std::size_t other = 0; other < size; ++other) {
                if ((other & mask) == other) sub += f[other];
                if ((other & mask) == mask) sup += f[other];
            }
            REQUIRE(below[mask] == sub);
            REQUIRE(above[mask] == sup);
        }
        subset_mobius(below);
        REQUIRE(below == f);
        std::vector<int> values(1 + rng() % 30);
        for (auto& x : values) x = static_cast<int>(rng() % size);
        const auto got = bit_problem(values, bits);
        for (std::size_t i = 0; i < values.size(); ++i) {
            long long a = 0;
            long long b = 0;
            long long c = 0;
            for (int y : values) {
                a += (values[i] | y) == values[i];
                b += (values[i] & y) == values[i];
                c += (values[i] & y) != 0;
            }
            REQUIRE(got.subsets[i] == a);
            REQUIRE(got.supersets[i] == b);
            REQUIRE(got.intersecting[i] == c);
        }
    }
}
