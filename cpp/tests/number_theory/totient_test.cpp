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

TEST_CASE("Euler's totient") {
    CHECK(euler_phi(1) == 1);
    CHECK(euler_phi(36) == 12);
    CHECK(euler_phi(1'000'000'007LL) == 1'000'000'006LL);
    const auto table = phi_up_to(2000);
    for (int n = 1; n <= 2000; ++n) {
        int coprime = 0;
        for (int k = 1; k <= n; ++k) coprime += std::gcd(k, n) == 1;
        REQUIRE(euler_phi(n) == coprime);
        REQUIRE(table[static_cast<std::size_t>(n)] == coprime);
        long long sum = 0;
        for (int k = 1; k <= n; ++k) sum += std::gcd(k, n);
        REQUIRE(gcd_sum(n) == sum);
    }
    for (long long a = 1; a < 50; ++a)
        for (long long n = 2; n < 50; ++n)
            if (std::gcd(a, n) == 1) REQUIRE(mod_pow(a, euler_phi(n), n) == 1);
}
