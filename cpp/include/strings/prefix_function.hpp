#pragma once

#include <algorithm>
#include <string_view>
#include <vector>

namespace ps::strings {

// pi[i] = length of the longest proper prefix of s[0..i] that is also a suffix of it (a border).
inline std::vector<int> prefix_function(std::string_view s) {
    const int n = static_cast<int>(s.size());
    std::vector<int> pi(s.size(), 0);
    for (int i = 1; i < n; ++i) {
        int k = pi[i - 1];
        while (k > 0 && s[i] != s[k]) k = pi[k - 1];
        if (s[i] == s[k]) ++k;
        pi[i] = k;
    }
    return pi;
}

// Knuth–Morris–Pratt: every start position of pattern in text, O(n + m).
inline std::vector<int> kmp_search(std::string_view text, std::string_view pattern) {
    std::vector<int> found;
    const int m = static_cast<int>(pattern.size());
    if (m == 0) return found;
    const std::vector<int> pi = prefix_function(pattern);
    int k = 0;
    for (int i = 0; i < static_cast<int>(text.size()); ++i) {
        while (k > 0 && (k == m || text[i] != pattern[k])) k = pi[k - 1];
        if (text[i] == pattern[k]) ++k;
        if (k == m) found.push_back(i - m + 1);
    }
    return found;
}

// count[len] = number of occurrences of the prefix of length len in s, for len = 0..n (count[0] = n + 1).
inline std::vector<long long> count_prefix_occurrences(std::string_view s) {
    const int n = static_cast<int>(s.size());
    const std::vector<int> pi = prefix_function(s);
    std::vector<long long> count(s.size() + 1, 0);
    for (int i = 0; i < n; ++i) ++count[pi[i]];
    for (int len = n; len > 0; --len) count[pi[len - 1]] += count[len];
    for (auto& c : count) ++c;
    return count;
}

// Every border length of s (proper prefixes that are also suffixes), in increasing order.
inline std::vector<int> borders(std::string_view s) {
    std::vector<int> result;
    if (s.empty()) return result;
    const std::vector<int> pi = prefix_function(s);
    for (int k = pi.back(); k > 0; k = pi[k - 1]) result.push_back(k);
    std::reverse(result.begin(), result.end());
    return result;
}

// The smallest p > 0 with s[i] == s[i + p] for every valid i (p = n when there is no border).
inline int shortest_period(std::string_view s) {
    if (s.empty()) return 0;
    return static_cast<int>(s.size()) - prefix_function(s).back();
}

// Automaton over the letters first .. first + alphabet − 1: next[state][c] = length of the longest prefix of the
// pattern that is a suffix of (the matched prefix of length state) followed by c. State m is a full match.
inline std::vector<std::vector<int>> prefix_automaton(std::string_view pattern, int alphabet = 26, char first = 'a') {
    const int m = static_cast<int>(pattern.size());
    const std::vector<int> pi = prefix_function(pattern);
    std::vector<std::vector<int>> next(pattern.size() + 1, std::vector<int>(static_cast<std::size_t>(alphabet), 0));
    for (int state = 0; state <= m; ++state) {
        for (int c = 0; c < alphabet; ++c) {
            if (state < m && pattern[state] - first == c) next[state][c] = state + 1;
            else if (state > 0) next[state][c] = next[pi[state - 1]][c];
        }
    }
    return next;
}

}
