#pragma once

#include <algorithm>
#include <string_view>
#include <vector>

namespace ps::strings {

// z[i] = length of the longest common prefix of s and s[i..]; by convention z[0] = n.
template <class Sequence>
std::vector<int> z_function(const Sequence& s) {
    const int n = static_cast<int>(s.size());
    std::vector<int> z(s.size(), 0);
    if (n == 0) return z;
    z[0] = n;
    for (int i = 1, left = 0, right = 0; i < n; ++i) {
        if (i < right) z[i] = std::min(right - i, z[i - left]);
        while (i + z[i] < n && s[z[i]] == s[i + z[i]]) ++z[i];
        if (i + z[i] > right) {
            left = i;
            right = i + z[i];
        }
    }
    return z;
}

// Every start position of pattern in text, using z of pattern + separator + text.
inline std::vector<int> z_search(std::string_view text, std::string_view pattern) {
    std::vector<int> found;
    if (pattern.empty()) return found;
    std::vector<int> joined;
    joined.reserve(pattern.size() + text.size() + 1);
    for (char c : pattern) joined.push_back(static_cast<unsigned char>(c));
    joined.push_back(-1);
    for (char c : text) joined.push_back(static_cast<unsigned char>(c));
    const std::vector<int> z = z_function(joined);
    const int m = static_cast<int>(pattern.size());
    for (int i = m + 1; i < static_cast<int>(joined.size()); ++i) {
        if (z[i] >= m) found.push_back(i - m - 1);
    }
    return found;
}

// For every position i of text: the length of the longest common prefix of pattern and text[i..].
inline std::vector<int> match_lengths(std::string_view text, std::string_view pattern) {
    std::vector<int> joined;
    for (char c : pattern) joined.push_back(static_cast<unsigned char>(c));
    joined.push_back(-1);
    for (char c : text) joined.push_back(static_cast<unsigned char>(c));
    const std::vector<int> z = z_function(joined);
    return {z.begin() + static_cast<long>(pattern.size()) + 1, z.end()};
}

// The shortest t with s = t repeated n / |t| times; returns |t|.
inline int smallest_full_period(std::string_view s) {
    const int n = static_cast<int>(s.size());
    const std::vector<int> z = z_function(s);
    for (int p = 1; p < n; ++p) {
        if (n % p == 0 && p + z[p] == n) return p;
    }
    return n;
}

}
