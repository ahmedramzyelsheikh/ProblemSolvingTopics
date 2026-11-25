#pragma once

#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

#include "number_theory/gcd.hpp"

namespace ps::number_theory {

struct Congruence {
    long long remainder;
    long long modulus;
};

inline std::optional<Congruence> chinese_remainder(const std::vector<Congruence>& system) {
    long long r = 0;
    long long m = 1;
    for (const auto& [ri, mi] : system) {
        if (mi <= 0) throw std::invalid_argument("moduli must be positive");
        const long long b = ((ri % mi) + mi) % mi;
        const auto [g, p, q] = extended_gcd(m, mi);
        const long long diff = b - r;
        if (diff % g != 0) return std::nullopt;
        const long long step = mi / g;
        const __int128 k = static_cast<__int128>(diff / g) % step * p % step;
        const __int128 next_m = static_cast<__int128>(m) * step;
        if (next_m > static_cast<__int128>(4'000'000'000'000'000'000LL)) throw std::overflow_error("combined modulus too large");
        __int128 next_r = (static_cast<__int128>(r) + static_cast<__int128>(m) * k) % next_m;
        if (next_r < 0) next_r += next_m;
        r = static_cast<long long>(next_r);
        m = static_cast<long long>(next_m);
    }
    return Congruence{r, m};
}

}
