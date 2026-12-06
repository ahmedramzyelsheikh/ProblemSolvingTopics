#pragma once

#include <string>
#include <string_view>

namespace ps::strings {

// The smallest index r such that the rotation s[r..] + s[..r) is lexicographically minimal, O(n).
// Duval's algorithm on s + s: the minimal rotation starts at the last Lyndon factor that begins before n.
inline int minimum_rotation(std::string_view s) {
    const int n = static_cast<int>(s.size());
    const std::string t = std::string(s) + std::string(s);
    int i = 0;
    int answer = 0;
    while (i < n) {
        answer = i;
        int j = i + 1;
        int k = i;
        while (j < 2 * n && t[k] <= t[j]) {
            k = t[k] < t[j] ? i : k + 1;
            ++j;
        }
        while (i <= k) i += j - k;
    }
    return answer;
}

// The lexicographically minimal rotation itself: a canonical form for strings read around a circle.
inline std::string canonical_rotation(std::string_view s) {
    const std::size_t r = static_cast<std::size_t>(minimum_rotation(s));
    return std::string(s.substr(r)) + std::string(s.substr(0, r));
}

// Is b a rotation of a?
inline bool are_rotations(std::string_view a, std::string_view b) {
    return a.size() == b.size() && canonical_rotation(a) == canonical_rotation(b);
}

}
