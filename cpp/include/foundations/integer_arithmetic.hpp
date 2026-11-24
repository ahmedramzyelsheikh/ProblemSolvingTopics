#pragma once

namespace ps::foundations {

inline long long floor_div(long long a, long long b) {
    long long q = a / b;
    if (a % b != 0 && ((a < 0) != (b < 0))) --q;
    return q;
}

inline long long ceil_div(long long a, long long b) {
    long long q = a / b;
    if (a % b != 0 && ((a < 0) == (b < 0))) ++q;
    return q;
}

inline long long midpoint(long long a, long long b) {
    return (a & b) + ((a ^ b) >> 1);
}

inline long long normalize_mod(long long a, long long m) {
    a %= m;
    return a < 0 ? a + m : a;
}

inline long long add_mod(long long a, long long b, long long m) {
    a += b;
    return a >= m ? a - m : a;
}

inline long long sub_mod(long long a, long long b, long long m) {
    a -= b;
    return a < 0 ? a + m : a;
}

inline long long mul_mod(long long a, long long b, long long m) {
    return static_cast<long long>(static_cast<__int128>(a) * b % m);
}

inline bool add_overflows(long long a, long long b) {
    long long result;
    return __builtin_add_overflow(a, b, &result);
}

inline bool mul_overflows(long long a, long long b) {
    long long result;
    return __builtin_mul_overflow(a, b, &result);
}

}
