#include <doctest/doctest.h>

#include <algorithm>
#include <cmath>
#include <numeric>
#include <vector>

#include "math/probability.hpp"

using namespace ps::math;

TEST_CASE("fractions modulo a prime") {
    const long long mod = 998'244'353;
    CHECK(fraction_mod(1, 2, mod) == 499'122'177);
    CHECK(fraction_mod(1, 2, mod) * 2 % mod == 1);
    CHECK(fraction_mod(-1, 3, mod) * 3 % mod == mod - 1);
}

TEST_CASE("coupon collector") {
    CHECK(coupon_collector_expected(1) == doctest::Approx(1.0));
    CHECK(coupon_collector_expected(2) == doctest::Approx(3.0));
    CHECK(coupon_collector_expected(6) == doctest::Approx(14.7));
    const long long mod = 1'000'000'007;
    CHECK(coupon_collector_mod(2, mod) == 3);
    CHECK(coupon_collector_mod(6, mod) == fraction_mod(147, 10, mod));
}

TEST_CASE("expected maximum of dice matches enumeration") {
    CHECK(expected_maximum_of_dice(6, 1) == doctest::Approx(3.5));
    CHECK(expected_maximum_of_dice(6, 2) == doctest::Approx(161.0 / 36.0));
    for (int faces = 1; faces <= 6; ++faces) {
        for (int dice = 1; dice <= 4; ++dice) {
            long long outcomes = 1;
            for (int d = 0; d < dice; ++d) outcomes *= faces;
            double total = 0;
            for (long long code = 0; code < outcomes; ++code) {
                long long rest = code;
                int best = 0;
                for (int d = 0; d < dice; ++d) {
                    best = std::max(best, static_cast<int>(rest % faces) + 1);
                    rest /= faces;
                }
                total += best;
            }
            REQUIRE(expected_maximum_of_dice(faces, dice) == doctest::Approx(total / static_cast<double>(outcomes)));
        }
    }
}

TEST_CASE("expected inversions of a random permutation") {
    for (int n = 0; n <= 7; ++n) {
        std::vector<int> p(static_cast<std::size_t>(n));
        std::iota(p.begin(), p.end(), 0);
        long long inversions = 0;
        long long permutations = 0;
        do {
            ++permutations;
            for (int i = 0; i < n; ++i)
                for (int j = i + 1; j < n; ++j) inversions += p[static_cast<std::size_t>(i)] > p[static_cast<std::size_t>(j)] ? 1 : 0;
        } while (std::next_permutation(p.begin(), p.end()));
        REQUIRE(expected_inversions(n) == doctest::Approx(static_cast<double>(inversions) / static_cast<double>(permutations)));
    }
}
