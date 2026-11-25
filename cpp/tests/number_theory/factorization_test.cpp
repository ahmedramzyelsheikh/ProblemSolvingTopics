#include <doctest/doctest.h>

#include <algorithm>
#include <numeric>
#include <random>
#include <stdexcept>
#include <vector>

#include "number_theory/crt.hpp"
#include "number_theory/factorization.hpp"
#include "number_theory/gcd.hpp"
#include "number_theory/modular.hpp"
#include "number_theory/sieve.hpp"
#include "number_theory/totient.hpp"

using namespace ps::number_theory;

TEST_CASE("factorization and divisor functions") {
    CHECK(factorize(360) == Factorization{{2, 3}, {3, 2}, {5, 1}});
    CHECK(factorize(1).empty());
    CHECK(factorize(999'999'999'989LL) == Factorization{{999'999'999'989LL, 1}});
    CHECK(count_divisors(factorize(360)) == 24);
    CHECK(sum_divisors(factorize(360)) == 1170);
    CHECK(divisors(36) == std::vector<long long>{1, 2, 3, 4, 6, 9, 12, 18, 36});
    const auto sieve = linear_sieve(5000);
    const auto counts = divisor_counts_up_to(5000);
    for (int n = 1; n <= 5000; ++n) {
        const auto factors = factorize(n);
        REQUIRE(factorize_with_spf(n, sieve.smallest_prime_factor) == factors);
        const auto ds = divisors(n);
        REQUIRE(static_cast<long long>(ds.size()) == count_divisors(factors));
        REQUIRE(counts[static_cast<std::size_t>(n)] == static_cast<int>(ds.size()));
        REQUIRE(std::accumulate(ds.begin(), ds.end(), 0LL) == sum_divisors(factors));
        long long product = 1;
        for (const auto& [p, e] : factors)
            for (int k = 0; k < e; ++k) product *= p;
        REQUIRE(product == n);
    }
}
