#include <doctest/doctest.h>

#include <random>
#include <vector>

#include "dynamic_programming/lis.hpp"

using namespace ps::dp;

TEST_CASE("longest increasing subsequences, reconstruction and counting") {
    const std::vector<long long> a{3, 1, 4, 1, 5, 9, 2, 6};
    CHECK(lis_length(a) == 4);
    CHECK(lis_length(a, false) == 4);
    CHECK(lis_length({2, 2, 2}, false) == 3);
    CHECK(lis_length({}) == 0);
    std::mt19937_64 rng(903);
    for (int iteration = 0; iteration < 300; ++iteration) {
        const int n = static_cast<int>(rng() % 13);
        std::vector<long long> v(static_cast<std::size_t>(n));
        for (auto& x : v) x = static_cast<long long>(rng() % 8);
        int strict = 0;
        int loose = 0;
        long long count = 0;
        for (int mask = 1; mask < (1 << n); ++mask) {
            long long last = -1;
            bool inc = true;
            bool nondec = true;
            bool first = true;
            for (int i = 0; i < n; ++i) {
                if (!(mask >> i & 1)) continue;
                if (!first) {
                    if (v[i] <= last) inc = false;
                    if (v[i] < last) nondec = false;
                }
                first = false;
                last = v[i];
            }
            const int bits = __builtin_popcount(static_cast<unsigned>(mask));
            if (nondec) loose = std::max(loose, bits);
            if (inc) {
                if (bits > strict) {
                    strict = bits;
                    count = 0;
                }
                if (bits == strict) ++count;
            }
        }
        REQUIRE(lis_length(v) == strict);
        REQUIRE(lis_length(v, false) == loose);
        const auto indices = lis_indices(v);
        REQUIRE(static_cast<int>(indices.size()) == strict);
        for (std::size_t i = 1; i < indices.size(); ++i) {
            REQUIRE(indices[i - 1] < indices[i]);
            REQUIRE(v[indices[i - 1]] < v[indices[i]]);
        }
        const auto [length, ways] = count_lis(v, 1'000'000'007);
        REQUIRE(length == strict);
        REQUIRE(ways == (n == 0 ? 0 : count));
    }
}
