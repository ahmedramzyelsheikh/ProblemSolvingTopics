#pragma once

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <vector>

namespace ps::dp {

inline double dice_probability(int dice, int lo, int hi) {
    if (dice < 0) throw std::invalid_argument("negative number of dice");
    std::vector<double> probability(static_cast<std::size_t>(6 * dice) + 1, 0.0);
    probability[0] = 1.0;
    for (int round = 1; round <= dice; ++round) {
        std::vector<double> next(probability.size(), 0.0);
        for (int s = 0; s <= 6 * (round - 1); ++s) {
            if (probability[s] == 0.0) continue;
            for (int face = 1; face <= 6; ++face) next[s + face] += probability[s] / 6.0;
        }
        probability.swap(next);
    }
    double total = 0.0;
    for (int s = std::max(lo, 0); s <= hi && s <= 6 * dice; ++s) total += probability[s];
    return total;
}

inline double expected_maximum(int draws, int k) {
    if (draws < 1 || k < 1) throw std::invalid_argument("need at least one draw and one value");
    double expected = 0.0;
    for (int x = 1; x <= k; ++x) {
        const double at_most = std::pow(static_cast<double>(x) / k, draws);
        const double below = std::pow(static_cast<double>(x - 1) / k, draws);
        expected += x * (at_most - below);
    }
    return expected;
}

inline double expected_rolls_to_reach(int target, int sides) {
    if (target < 0 || sides < 1) throw std::invalid_argument("invalid target or die");
    std::vector<double> expected(static_cast<std::size_t>(target) + static_cast<std::size_t>(sides) + 1, 0.0);
    double window = 0.0;
    for (int s = target - 1; s >= 0; --s) {
        window += expected[s + 1];
        if (s + 1 + sides <= target + sides) window -= expected[s + 1 + sides];
        expected[s] = 1.0 + window / sides;
    }
    return expected[0];
}

}
