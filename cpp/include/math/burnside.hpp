#pragma once

#include <stdexcept>

#include "number_theory/factorization.hpp"
#include "number_theory/modular.hpp"
#include "number_theory/totient.hpp"

namespace ps::math {

inline long long count_necklaces(long long n, long long colors, long long p) {
    if (n < 1 || colors < 0) throw std::invalid_argument("need n >= 1 and colors >= 0");
    long long total = 0;
    for (long long d : number_theory::divisors(n)) {
        total = (total + number_theory::euler_phi(d) % p * number_theory::mod_pow(colors, n / d, p)) % p;
    }
    return total * number_theory::mod_inverse_prime(n % p, p) % p;
}

inline long long count_bracelets(long long n, long long colors, long long p) {
    if (n < 1 || colors < 0) throw std::invalid_argument("need n >= 1 and colors >= 0");
    const long long rotations = count_necklaces(n, colors, p) * (n % p) % p;
    long long reflections;
    if (n % 2 == 1) {
        reflections = (n % p) * number_theory::mod_pow(colors, (n + 1) / 2, p) % p;
    } else {
        const long long half = (n / 2) % p;
        reflections = (half * number_theory::mod_pow(colors, n / 2, p) + half * number_theory::mod_pow(colors, n / 2 + 1, p)) % p;
    }
    return (rotations + reflections) % p * number_theory::mod_inverse_prime((2 * n) % p, p) % p;
}

}
