#pragma once

#include <cstdlib>
#include <optional>
#include <stdexcept>

namespace ps::number_theory {

inline long long gcd(long long a, long long b) {
    a = std::llabs(a);
    b = std::llabs(b);
    while (b != 0) {
        const long long r = a % b;
        a = b;
        b = r;
    }
    return a;
}

inline long long lcm(long long a, long long b) {
    if (a == 0 || b == 0) return 0;
    const __int128 result = static_cast<__int128>(std::llabs(a) / gcd(a, b)) * std::llabs(b);
    if (result > static_cast<__int128>(9'223'372'036'854'775'807LL)) throw std::overflow_error("lcm does not fit in 64 bits");
    return static_cast<long long>(result);
}

struct ExtendedGcd {
    long long g;
    long long x;
    long long y;
};

inline ExtendedGcd extended_gcd(long long a, long long b) {
    long long old_r = a;
    long long r = b;
    long long old_x = 1;
    long long x = 0;
    long long old_y = 0;
    long long y = 1;
    while (r != 0) {
        const long long q = old_r / r;
        const long long next_r = old_r - q * r;
        old_r = r;
        r = next_r;
        const long long next_x = old_x - q * x;
        old_x = x;
        x = next_x;
        const long long next_y = old_y - q * y;
        old_y = y;
        y = next_y;
    }
    if (old_r < 0) return {-old_r, -old_x, -old_y};
    return {old_r, old_x, old_y};
}

struct DiophantineSolution {
    long long x;
    long long y;
    long long step_x;
    long long step_y;
};

inline std::optional<DiophantineSolution> solve_linear_diophantine(long long a, long long b, long long c) {
    if (a == 0 && b == 0) {
        if (c != 0) return std::nullopt;
        return DiophantineSolution{0, 0, 0, 0};
    }
    const auto [g, x0, y0] = extended_gcd(a, b);
    if (c % g != 0) return std::nullopt;
    const long long k = c / g;
    return DiophantineSolution{
        static_cast<long long>(static_cast<__int128>(x0) * k),
        static_cast<long long>(static_cast<__int128>(y0) * k),
        b / g,
        -(a / g),
    };
}

}
