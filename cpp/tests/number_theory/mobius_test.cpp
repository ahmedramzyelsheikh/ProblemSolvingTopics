#include <doctest/doctest.h>

#include <numeric>
#include <random>
#include <vector>

#include "number_theory/mobius.hpp"
#include "number_theory/totient.hpp"

using namespace ps::number_theory;

TEST_CASE("Mobius function") {
    const auto mu = mobius_up_to(10000);
    CHECK(mu[1] == 1);
    CHECK(mu[2] == -1);
    CHECK(mu[4] == 0);
    CHECK(mu[30] == -1);
    CHECK(mu[6] == 1);
    for (int n = 1; n <= 10000; ++n) {
        REQUIRE(mu[static_cast<std::size_t>(n)] == mobius(n));
        long long divisor_sum = 0;
        for (int d = 1; d * d <= n; ++d) {
            if (n % d != 0) continue;
            divisor_sum += mu[static_cast<std::size_t>(d)];
            if (d != n / d) divisor_sum += mu[static_cast<std::size_t>(n / d)];
        }
        REQUIRE(divisor_sum == (n == 1 ? 1 : 0));
    }
}

TEST_CASE("count coprime pairs in an array") {
    CHECK(count_coprime_pairs({5, 4, 20, 1, 16, 17, 5, 15}) == 19);
    CHECK(count_coprime_pairs({}) == 0);
    std::mt19937_64 rng(151);
    for (int iteration = 0; iteration < 200; ++iteration) {
        std::vector<int> values(rng() % 30);
        for (auto& v : values) v = 1 + static_cast<int>(rng() % 60);
        long long expected = 0;
        for (std::size_t i = 0; i < values.size(); ++i)
            for (std::size_t j = i + 1; j < values.size(); ++j) expected += std::gcd(values[i], values[j]) == 1 ? 1 : 0;
        REQUIRE(count_coprime_pairs(values) == expected);
    }
}

TEST_CASE("ordered coprime pairs up to n") {
    for (int n = 1; n <= 150; ++n) {
        long long expected = 0;
        for (int i = 1; i <= n; ++i)
            for (int j = 1; j <= n; ++j) expected += std::gcd(i, j) == 1 ? 1 : 0;
        REQUIRE(count_coprime_ordered_pairs_up_to(n) == expected);
    }
    const auto phi = phi_up_to(1'000'000);
    long long phi_sum = 0;
    for (int k = 1; k <= 1'000'000; ++k) phi_sum += phi[static_cast<std::size_t>(k)];
    CHECK(count_coprime_ordered_pairs_up_to(1'000'000) == 2 * phi_sum - 1);
}
