#pragma once

#include <bit>
#include <cstdint>
#include <cstdlib>
#include <stdexcept>
#include <vector>

namespace ps::core_techniques {

inline int popcount(std::uint64_t x) {
    int count = 0;
    while (x != 0) {
        x &= x - 1;
        ++count;
    }
    return count;
}

inline std::uint64_t lowest_set_bit(std::uint64_t x) {
    return x & (~x + 1);
}

inline bool is_power_of_two(std::uint64_t x) {
    return x != 0 && (x & (x - 1)) == 0;
}

inline int highest_bit_index(std::uint64_t x) {
    return x == 0 ? -1 : 63 - std::countl_zero(x);
}

inline std::vector<std::uint32_t> submasks(std::uint32_t mask) {
    std::vector<std::uint32_t> result;
    for (std::uint32_t sub = mask;; sub = (sub - 1) & mask) {
        result.push_back(sub);
        if (sub == 0) break;
    }
    return result;
}

inline std::vector<std::uint32_t> masks_with_k_bits(int n, int k) {
    if (n < 0 || n > 30 || k < 0 || k > n) throw std::invalid_argument("need 0 <= k <= n <= 30");
    if (k == 0) return {0};
    std::vector<std::uint32_t> result;
    const std::uint32_t limit = 1u << n;
    std::uint32_t x = (1u << k) - 1;
    while (x < limit) {
        result.push_back(x);
        const std::uint32_t lowest = x & (~x + 1);
        const std::uint32_t ripple = x + lowest;
        x = (((ripple ^ x) >> 2) / lowest) | ripple;
    }
    return result;
}

inline std::vector<std::uint32_t> gray_code(int n) {
    if (n < 0 || n > 30) throw std::invalid_argument("need 0 <= n <= 30");
    std::vector<std::uint32_t> result(1u << n);
    for (std::uint32_t i = 0; i < result.size(); ++i) result[i] = i ^ (i >> 1);
    return result;
}

inline std::uint64_t xor_up_to(std::uint64_t n) {
    switch (n % 4) {
        case 0: return n;
        case 1: return 1;
        case 2: return n + 1;
        default: return 0;
    }
}

inline long long min_subset_difference(const std::vector<long long>& weights) {
    const std::size_t n = weights.size();
    if (n > 30) throw std::invalid_argument("at most 30 weights");
    long long total = 0;
    for (long long w : weights) total += w;
    long long subset = 0;
    long long best = std::llabs(total);
    std::uint32_t previous = 0;
    for (std::uint32_t i = 1; i < (1u << n); ++i) {
        const std::uint32_t code = i ^ (i >> 1);
        const std::uint32_t flipped = code ^ previous;
        const int bit = std::countr_zero(flipped);
        subset += (code & flipped) ? weights[bit] : -weights[bit];
        best = std::min(best, std::llabs(total - 2 * subset));
        previous = code;
    }
    return best;
}

}
