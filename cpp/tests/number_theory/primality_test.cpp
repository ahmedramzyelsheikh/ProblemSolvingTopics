#include <doctest/doctest.h>

#include <random>
#include <vector>

#include "number_theory/primality.hpp"
#include "number_theory/sieve.hpp"

using namespace ps::number_theory;

TEST_CASE("Miller-Rabin agrees with the sieve and with known primes") {
    const auto sieve = sieve_of_eratosthenes(200000);
    for (int n = 0; n <= 200000; ++n) REQUIRE(is_prime(n) == sieve[static_cast<std::size_t>(n)]);
    CHECK(is_prime(1'000'000'007LL));
    CHECK(is_prime(998'244'353LL));
    CHECK(is_prime(999'999'999'999'999'989LL));
    CHECK(is_prime(9'223'372'036'854'775'783LL));
    CHECK_FALSE(is_prime(9'223'372'036'854'775'807LL));
    CHECK_FALSE(is_prime(3'215'031'751LL));
    CHECK_FALSE(is_prime(3'825'123'056'546'413'051LL));
    CHECK_FALSE(is_prime(1'000'000'007LL * 998'244'353LL));
    std::mt19937_64 rng(131);
    for (int iteration = 0; iteration < 3000; ++iteration) {
        const auto n = static_cast<long long>(rng() % 1'000'000'000'000ULL);
        REQUIRE(is_prime(n) == is_prime_trial(n));
    }
}

TEST_CASE("Pollard's rho factorises 64-bit numbers") {
    CHECK(factorize_large(1) == Factorization{});
    CHECK(factorize_large(360) == Factorization{{2, 3}, {3, 2}, {5, 1}});
    CHECK(factorize_large(1'000'000'007LL * 998'244'353LL) == Factorization{{998'244'353LL, 1}, {1'000'000'007LL, 1}});
    CHECK(factorize_large(999'999'999'999'999'989LL) == Factorization{{999'999'999'999'999'989LL, 1}});
    CHECK(factorize_large(4'611'686'014'132'420'609LL) == Factorization{{2'147'483'647LL, 2}});
    CHECK(factorize_large(1LL << 62) == Factorization{{2, 62}});
    std::mt19937_64 rng(132);
    for (int iteration = 0; iteration < 300; ++iteration) {
        const auto n = 1 + static_cast<long long>(rng() % 1'000'000'000'000ULL);
        REQUIRE(factorize_large(n) == factorize(n));
    }
    for (int iteration = 0; iteration < 50; ++iteration) {
        const auto n = 1 + static_cast<long long>(rng() >> 2);
        long long product = 1;
        for (const auto& [p, e] : factorize_large(n)) {
            REQUIRE(is_prime(p));
            for (int k = 0; k < e; ++k) product *= p;
        }
        REQUIRE(product == n);
    }
}
