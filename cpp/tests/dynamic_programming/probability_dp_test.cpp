#include <doctest/doctest.h>

#include <cmath>
#include <functional>
#include <vector>

#include "dynamic_programming/probability_dp.hpp"

using namespace ps::dp;

TEST_CASE("probability and expected value DP") {
    CHECK(dice_probability(2, 9, 10) == doctest::Approx(7.0 / 36.0));
    CHECK(dice_probability(0, 0, 0) == doctest::Approx(1.0));
    CHECK(expected_maximum(2, 3) == doctest::Approx(22.0 / 9.0));
    CHECK(expected_rolls_to_reach(2, 2) == doctest::Approx(1.5));
    CHECK(expected_rolls_to_reach(10, 1) == doctest::Approx(10.0));
    for (int dice = 0; dice <= 4; ++dice) {
        std::vector<double> distribution(25, 0.0);
        std::function<void(int, int, double)> roll = [&](int left, int sum, double p) {
            if (left == 0) {
                distribution[sum] += p;
                return;
            }
            for (int face = 1; face <= 6; ++face) roll(left - 1, sum + face, p / 6.0);
        };
        roll(dice, 0, 1.0);
        for (int lo = 0; lo <= 24; lo += 3) {
            for (int hi = lo; hi <= 24; hi += 4) {
                double expected = 0.0;
                for (int s = lo; s <= hi; ++s) expected += distribution[s];
                REQUIRE(dice_probability(dice, lo, hi) == doctest::Approx(expected));
            }
        }
    }
    for (int draws = 1; draws <= 4; ++draws) {
        for (int k = 1; k <= 5; ++k) {
            double total = 0.0;
            std::function<void(int, int)> pick = [&](int left, int best) {
                if (left == 0) {
                    total += best;
                    return;
                }
                for (int x = 1; x <= k; ++x) pick(left - 1, std::max(best, x));
            };
            pick(draws, 0);
            REQUIRE(expected_maximum(draws, k) == doctest::Approx(total / std::pow(k, draws)));
        }
    }
    for (int target = 0; target <= 9; ++target) {
        for (int sides = 1; sides <= 4; ++sides) {
            std::function<double(int, double, int)> walk = [&](int sum, double p, int rolls) -> double {
                if (sum >= target) return p * rolls;
                double total = 0.0;
                for (int face = 1; face <= sides; ++face) total += walk(sum + face, p / sides, rolls + 1);
                return total;
            };
            REQUIRE(expected_rolls_to_reach(target, sides) == doctest::Approx(walk(0, 1.0, 0)));
        }
    }
}
