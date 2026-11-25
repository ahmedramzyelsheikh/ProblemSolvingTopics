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

TEST_CASE("primality and sieves agree") {
    const auto is_prime = sieve_of_eratosthenes(10000);
    const auto linear = linear_sieve(10000);
    for (int n = 0; n <= 10000; ++n) {
        REQUIRE(is_prime[static_cast<std::size_t>(n)] == is_prime_trial(n));
        if (n >= 2) REQUIRE((linear.smallest_prime_factor[static_cast<std::size_t>(n)] == n) == is_prime_trial(n));
    }
    CHECK(primes_up_to(30) == std::vector<int>{2, 3, 5, 7, 11, 13, 17, 19, 23, 29});
    CHECK(primes_up_to(1'000'000).size() == 78498);
    CHECK(linear.primes == primes_up_to(10000));
    for (int n = 2; n <= 10000; ++n) {
        const int p = linear.smallest_prime_factor[static_cast<std::size_t>(n)];
        REQUIRE(n % p == 0);
        REQUIRE(is_prime_trial(p));
        for (int d = 2; d < p; ++d) REQUIRE(n % d != 0);
    }
    CHECK(is_prime_trial(1'000'000'007LL));
    CHECK_FALSE(is_prime_trial(1'000'000'007LL * 3));
}

TEST_CASE("segmented sieve") {
    CHECK(segmented_primes(10, 30) == std::vector<long long>{11, 13, 17, 19, 23, 29});
    CHECK(segmented_primes(0, 1).empty());
    CHECK(segmented_primes(2, 2) == std::vector<long long>{2});
    const long long low = 1'000'000'000'000LL;
    const auto primes = segmented_primes(low, low + 1000);
    for (long long x = low; x <= low + 1000; ++x) {
        REQUIRE(std::binary_search(primes.begin(), primes.end(), x) == is_prime_trial(x));
    }
}
