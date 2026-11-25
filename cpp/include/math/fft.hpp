#pragma once

#include <cmath>
#include <complex>
#include <cstddef>
#include <cstdint>
#include <numbers>
#include <stdexcept>
#include <utility>
#include <vector>

#include "number_theory/modular.hpp"

namespace ps::math {

namespace detail {

inline void bit_reverse(std::size_t n, auto& a) {
    for (std::size_t i = 1, j = 0; i < n; ++i) {
        std::size_t bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) std::swap(a[i], a[j]);
    }
}

inline void fft(std::vector<std::complex<double>>& a, bool invert) {
    const std::size_t n = a.size();
    bit_reverse(n, a);
    for (std::size_t length = 2; length <= n; length <<= 1) {
        const double angle = 2 * std::numbers::pi / static_cast<double>(length) * (invert ? -1 : 1);
        const std::complex<double> root(std::cos(angle), std::sin(angle));
        for (std::size_t i = 0; i < n; i += length) {
            std::complex<double> w(1);
            for (std::size_t j = 0; j < length / 2; ++j) {
                const auto u = a[i + j];
                const auto v = a[i + j + length / 2] * w;
                a[i + j] = u + v;
                a[i + j + length / 2] = u - v;
                w *= root;
            }
        }
    }
    if (invert) {
        for (auto& x : a) x /= static_cast<double>(n);
    }
}

inline void ntt(std::vector<long long>& a, bool invert) {
    constexpr long long mod = 998'244'353;
    constexpr long long generator = 3;
    const std::size_t n = a.size();
    bit_reverse(n, a);
    for (std::size_t length = 2; length <= n; length <<= 1) {
        long long root = number_theory::mod_pow(generator, (mod - 1) / static_cast<long long>(length), mod);
        if (invert) root = number_theory::mod_inverse_prime(root, mod);
        for (std::size_t i = 0; i < n; i += length) {
            long long w = 1;
            for (std::size_t j = 0; j < length / 2; ++j) {
                const long long u = a[i + j];
                const long long v = a[i + j + length / 2] * w % mod;
                a[i + j] = u + v < mod ? u + v : u + v - mod;
                a[i + j + length / 2] = u - v >= 0 ? u - v : u - v + mod;
                w = w * root % mod;
            }
        }
    }
    if (invert) {
        const long long inverse_n = number_theory::mod_inverse_prime(static_cast<long long>(n), mod);
        for (auto& x : a) x = x * inverse_n % mod;
    }
}

inline std::size_t padded_size(std::size_t needed) {
    std::size_t n = 1;
    while (n < needed) n <<= 1;
    return n;
}

}

inline std::vector<long long> multiply_fft(const std::vector<long long>& a, const std::vector<long long>& b) {
    if (a.empty() || b.empty()) return {};
    const std::size_t n = detail::padded_size(a.size() + b.size() - 1);
    std::vector<std::complex<double>> fa(a.begin(), a.end());
    std::vector<std::complex<double>> fb(b.begin(), b.end());
    fa.resize(n);
    fb.resize(n);
    detail::fft(fa, false);
    detail::fft(fb, false);
    for (std::size_t i = 0; i < n; ++i) fa[i] *= fb[i];
    detail::fft(fa, true);
    std::vector<long long> result(a.size() + b.size() - 1);
    for (std::size_t i = 0; i < result.size(); ++i) result[i] = std::llround(fa[i].real());
    return result;
}

inline std::vector<long long> multiply_ntt(std::vector<long long> a, std::vector<long long> b) {
    constexpr long long mod = 998'244'353;
    if (a.empty() || b.empty()) return {};
    const std::size_t result_size = a.size() + b.size() - 1;
    const std::size_t n = detail::padded_size(result_size);
    if (n > (std::size_t{1} << 23)) throw std::length_error("too long for NTT modulo 998244353");
    for (auto& x : a) x = ((x % mod) + mod) % mod;
    for (auto& x : b) x = ((x % mod) + mod) % mod;
    a.resize(n);
    b.resize(n);
    detail::ntt(a, false);
    detail::ntt(b, false);
    for (std::size_t i = 0; i < n; ++i) a[i] = a[i] * b[i] % mod;
    detail::ntt(a, true);
    a.resize(result_size);
    return a;
}

}
