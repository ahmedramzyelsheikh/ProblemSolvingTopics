#pragma once

#include <algorithm>
#include <string_view>
#include <utility>
#include <vector>

namespace ps::strings {

// odd[i]:  the longest odd palindrome centred at i has length 2·odd[i] − 1.
// even[i]: the longest even palindrome centred between i − 1 and i has length 2·even[i].
struct PalindromeRadii {
    std::vector<int> odd;
    std::vector<int> even;
};

inline PalindromeRadii manacher(std::string_view s) {
    const int n = static_cast<int>(s.size());
    PalindromeRadii radii{std::vector<int>(s.size(), 0), std::vector<int>(s.size(), 0)};
    for (int i = 0, left = 0, right = -1; i < n; ++i) {
        int k = i > right ? 1 : std::min(radii.odd[left + right - i], right - i + 1);
        while (i - k >= 0 && i + k < n && s[i - k] == s[i + k]) ++k;
        radii.odd[i] = k--;
        if (i + k > right) {
            left = i - k;
            right = i + k;
        }
    }
    for (int i = 0, left = 0, right = -1; i < n; ++i) {
        int k = i > right ? 0 : std::min(radii.even[left + right - i + 1], right - i + 1);
        while (i - k - 1 >= 0 && i + k < n && s[i - k - 1] == s[i + k]) ++k;
        radii.even[i] = k--;
        if (i + k > right) {
            left = i - k - 1;
            right = i + k;
        }
    }
    return radii;
}

// The leftmost longest palindromic substring as (start, length).
inline std::pair<int, int> longest_palindrome(std::string_view s) {
    const PalindromeRadii radii = manacher(s);
    std::pair<int, int> best{0, 0};
    for (int i = 0; i < static_cast<int>(s.size()); ++i) {
        const int odd_length = 2 * radii.odd[i] - 1;
        const int odd_start = i - radii.odd[i] + 1;
        if (odd_length > best.second || (odd_length == best.second && odd_start < best.first)) best = {odd_start, odd_length};
        const int even_length = 2 * radii.even[i];
        const int even_start = i - radii.even[i];
        if (even_length > best.second || (even_length == best.second && even_start < best.first)) best = {even_start, even_length};
    }
    return best;
}

// Number of palindromic substrings, counted by position.
inline long long count_palindromic_substrings(std::string_view s) {
    const PalindromeRadii radii = manacher(s);
    long long total = 0;
    for (std::size_t i = 0; i < s.size(); ++i) total += radii.odd[i] + radii.even[i];
    return total;
}

// O(1) "is s[l, r) a palindrome?" after O(n) preprocessing.
class PalindromeChecker {
public:
    explicit PalindromeChecker(std::string_view s) : radii_(manacher(s)) {}

    bool is_palindrome(int left, int right) const {
        const int length = right - left;
        if (length <= 1) return true;
        const int centre = left + length / 2;
        return length % 2 == 1 ? radii_.odd[centre] >= length / 2 + 1 : radii_.even[centre] >= length / 2;
    }

private:
    PalindromeRadii radii_;
};

}
