#pragma once

#include <algorithm>
#include <chrono>
#include <cstdint>
#include <random>
#include <string_view>
#include <unordered_set>
#include <vector>

namespace ps::strings {

// Polynomial hash modulo the Mersenne prime 2^61 - 1 with a random base.
// get(l, r) is the hash of s[l, r): s[l]·B^(len−1) + … + s[r−1]·B^0.
class StringHash {
public:
    static constexpr std::uint64_t kMod = (1ULL << 61) - 1;

    static std::uint64_t mul(std::uint64_t a, std::uint64_t b) {
        const __uint128_t product = static_cast<__uint128_t>(a) * b;
        std::uint64_t result = static_cast<std::uint64_t>(product & kMod) + static_cast<std::uint64_t>(product >> 61);
        if (result >= kMod) result -= kMod;
        return result;
    }

    static std::uint64_t random_base() {
        std::mt19937_64 rng(static_cast<std::uint64_t>(std::chrono::steady_clock::now().time_since_epoch().count()));
        return 1000 + rng() % (kMod - 2000);
    }

    explicit StringHash(std::string_view s, std::uint64_t base = random_base())
        : base_(base), prefix_(s.size() + 1, 0), power_(s.size() + 1, 1) {
        for (std::size_t i = 0; i < s.size(); ++i) {
            prefix_[i + 1] = add(mul(prefix_[i], base_), static_cast<unsigned char>(s[i]) + 1ULL);
            power_[i + 1] = mul(power_[i], base_);
        }
    }

    std::uint64_t get(std::size_t left, std::size_t right) const {
        return sub(prefix_[right], mul(prefix_[left], power_[right - left]));
    }

    std::size_t size() const { return prefix_.size() - 1; }
    std::uint64_t base() const { return base_; }

private:
    static std::uint64_t add(std::uint64_t a, std::uint64_t b) {
        a += b;
        return a >= kMod ? a - kMod : a;
    }

    static std::uint64_t sub(std::uint64_t a, std::uint64_t b) { return a >= b ? a - b : a + kMod - b; }

    std::uint64_t base_;
    std::vector<std::uint64_t> prefix_;
    std::vector<std::uint64_t> power_;
};

// Every start position of pattern in text (Rabin–Karp).
inline std::vector<std::size_t> rabin_karp(std::string_view text, std::string_view pattern,
                                           std::uint64_t base = StringHash::random_base()) {
    std::vector<std::size_t> found;
    if (pattern.empty() || pattern.size() > text.size()) return found;
    const StringHash t(text, base);
    const std::uint64_t target = StringHash(pattern, base).get(0, pattern.size());
    for (std::size_t i = 0; i + pattern.size() <= text.size(); ++i) {
        if (t.get(i, i + pattern.size()) == target) found.push_back(i);
    }
    return found;
}

// Length of the longest common prefix of the suffixes starting at i and j.
inline std::size_t longest_common_prefix(const StringHash& h, std::size_t i, std::size_t j) {
    std::size_t low = 0;
    std::size_t high = h.size() - std::max(i, j);
    while (low < high) {
        const std::size_t mid = (low + high + 1) / 2;
        if (h.get(i, i + mid) == h.get(j, j + mid)) low = mid;
        else high = mid - 1;
    }
    return low;
}

// Lexicographic comparison of s[l1, r1) and s[l2, r2) in O(log n): −1, 0 or 1.
inline int compare_substrings(const StringHash& h, std::string_view s, std::size_t l1, std::size_t r1, std::size_t l2,
                              std::size_t r2) {
    const std::size_t len1 = r1 - l1;
    const std::size_t len2 = r2 - l2;
    const std::size_t common = std::min({longest_common_prefix(h, l1, l2), len1, len2});
    if (common == len1 || common == len2) return len1 == len2 ? 0 : (len1 < len2 ? -1 : 1);
    return static_cast<unsigned char>(s[l1 + common]) < static_cast<unsigned char>(s[l2 + common]) ? -1 : 1;
}

// Length of the longest substring that occurs at least twice (occurrences may overlap).
inline std::size_t longest_repeated_substring(std::string_view s, std::uint64_t base = StringHash::random_base()) {
    const StringHash h(s, base);
    const auto repeats = [&](std::size_t length) {
        std::unordered_set<std::uint64_t> seen;
        for (std::size_t i = 0; i + length <= s.size(); ++i) {
            if (!seen.insert(h.get(i, i + length)).second) return true;
        }
        return false;
    };
    std::size_t low = 0;
    std::size_t high = s.empty() ? 0 : s.size() - 1;
    while (low < high) {
        const std::size_t mid = (low + high + 1) / 2;
        if (repeats(mid)) low = mid;
        else high = mid - 1;
    }
    return low;
}

}
