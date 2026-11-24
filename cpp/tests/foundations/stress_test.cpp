#include <doctest/doctest.h>

#include <algorithm>
#include <random>
#include <vector>

#include "foundations/max_subarray.hpp"
#include "foundations/stress.hpp"

using namespace ps::foundations;

namespace {

std::vector<long long> random_array(std::mt19937_64& rng, int iteration) {
    const int max_length = 1 + std::min(iteration / 20, 9);
    const int n = 1 + static_cast<int>(rng() % max_length);
    std::vector<long long> a(n);
    for (auto& x : a) x = static_cast<long long>(rng() % 21) - 10;
    return a;
}

long long kadane_with_zero_start(const std::vector<long long>& a) {
    long long current = 0;
    long long best = 0;
    for (long long x : a) {
        current = std::max(0LL, current + x);
        best = std::max(best, current);
    }
    return best;
}

}

TEST_CASE("stress: a correct solution survives many random tests") {
    const auto counterexample =
        find_counterexample(random_array, max_subarray_kadane, max_subarray_cubic, 2000, 7);
    CHECK_FALSE(counterexample.has_value());
}

TEST_CASE("stress: a classic Kadane bug is caught on an all-negative array") {
    const auto counterexample =
        find_counterexample(random_array, kadane_with_zero_start, max_subarray_cubic, 2000, 7);
    REQUIRE(counterexample.has_value());
    CHECK(std::all_of(counterexample->begin(), counterexample->end(), [](long long x) { return x < 0; }));
    CHECK(kadane_with_zero_start(*counterexample) != max_subarray_cubic(*counterexample));
}
