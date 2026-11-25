#pragma once

#include <cstddef>
#include <stdexcept>
#include <vector>

#include "math/binomial.hpp"

namespace ps::math {

inline std::vector<long long> catalan_numbers(int n, long long p) {
    const Binomial binomial(2 * n, p);
    std::vector<long long> catalan(static_cast<std::size_t>(n) + 1);
    for (int i = 0; i <= n; ++i) {
        catalan[static_cast<std::size_t>(i)] =
            binomial.choose(2 * i, i) * number_theory::mod_inverse_prime(i + 1, p) % p;
    }
    return catalan;
}

inline std::vector<std::vector<long long>> stirling_second_kind(int n, long long p) {
    if (n < 0) throw std::invalid_argument("n must be non-negative");
    std::vector<std::vector<long long>> s(static_cast<std::size_t>(n) + 1, std::vector<long long>(static_cast<std::size_t>(n) + 1, 0));
    s[0][0] = 1;
    for (std::size_t i = 1; i < s.size(); ++i) {
        for (std::size_t k = 1; k <= i; ++k) {
            s[i][k] = (s[i - 1][k - 1] + static_cast<long long>(k) * s[i - 1][k]) % p;
        }
    }
    return s;
}

inline std::vector<std::vector<long long>> stirling_first_kind(int n, long long p) {
    if (n < 0) throw std::invalid_argument("n must be non-negative");
    std::vector<std::vector<long long>> c(static_cast<std::size_t>(n) + 1, std::vector<long long>(static_cast<std::size_t>(n) + 1, 0));
    c[0][0] = 1;
    for (std::size_t i = 1; i < c.size(); ++i) {
        for (std::size_t k = 1; k <= i; ++k) {
            c[i][k] = (c[i - 1][k - 1] + static_cast<long long>(i - 1) * c[i - 1][k]) % p;
        }
    }
    return c;
}

inline std::vector<long long> bell_numbers(int n, long long p) {
    const auto s = stirling_second_kind(n, p);
    std::vector<long long> bell(static_cast<std::size_t>(n) + 1, 0);
    for (std::size_t i = 0; i < s.size(); ++i) {
        for (std::size_t k = 0; k <= i; ++k) bell[i] = (bell[i] + s[i][k]) % p;
    }
    return bell;
}

}
