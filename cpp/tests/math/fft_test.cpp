#include <doctest/doctest.h>

#include <random>
#include <vector>

#include "math/fft.hpp"

using namespace ps::math;

namespace {

std::vector<long long> naive(const std::vector<long long>& a, const std::vector<long long>& b, long long mod) {
    if (a.empty() || b.empty()) return {};
    std::vector<long long> c(a.size() + b.size() - 1, 0);
    for (std::size_t i = 0; i < a.size(); ++i)
        for (std::size_t j = 0; j < b.size(); ++j) c[i + j] = (c[i + j] + a[i] * b[j]) % mod;
    return c;
}

}

TEST_CASE("FFT multiplies integer polynomials") {
    CHECK(multiply_fft({1, 2, 3}, {4, 5}) == std::vector<long long>{4, 13, 22, 15});
    CHECK(multiply_fft({}, {1}).empty());
    std::mt19937_64 rng(191);
    for (int iteration = 0; iteration < 100; ++iteration) {
        std::vector<long long> a(1 + rng() % 300);
        std::vector<long long> b(1 + rng() % 300);
        for (auto& x : a) x = static_cast<long long>(rng() % 1000);
        for (auto& x : b) x = static_cast<long long>(rng() % 1000);
        REQUIRE(multiply_fft(a, b) == naive(a, b, 1'000'000'000'000LL));
    }
}

TEST_CASE("NTT multiplies polynomials modulo 998244353") {
    const long long mod = 998'244'353;
    CHECK(multiply_ntt({1, 2, 3}, {4, 5}) == std::vector<long long>{4, 13, 22, 15});
    std::mt19937_64 rng(192);
    for (int iteration = 0; iteration < 100; ++iteration) {
        std::vector<long long> a(1 + rng() % 300);
        std::vector<long long> b(1 + rng() % 300);
        for (auto& x : a) x = static_cast<long long>(rng() % mod);
        for (auto& x : b) x = static_cast<long long>(rng() % mod);
        REQUIRE(multiply_ntt(a, b) == naive(a, b, mod));
    }
    std::vector<long long> big_a(200000, 1);
    std::vector<long long> big_b(200000, 1);
    const auto product = multiply_ntt(big_a, big_b);
    CHECK(product.size() == 399999);
    CHECK(product[199999] == 200000);
    CHECK(product[0] == 1);
}
