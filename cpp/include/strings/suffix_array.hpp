#pragma once

#include <algorithm>
#include <string>
#include <string_view>
#include <vector>

namespace ps::strings {

// Suffix array of an integer sequence by prefix doubling over cyclic shifts with counting sort, O(n log n).
// sa[i] = start of the i-th smallest suffix.
inline std::vector<int> suffix_array(const std::vector<int>& s) {
    std::vector<int> values = s;
    std::sort(values.begin(), values.end());
    values.erase(std::unique(values.begin(), values.end()), values.end());
    const int n = static_cast<int>(s.size()) + 1;
    std::vector<int> classes(static_cast<std::size_t>(n), 0);
    for (int i = 0; i + 1 < n; ++i) {
        classes[i] = static_cast<int>(std::lower_bound(values.begin(), values.end(), s[i]) - values.begin()) + 1;
    }
    const int alphabet = static_cast<int>(values.size()) + 1;
    std::vector<int> order(static_cast<std::size_t>(n));
    std::vector<int> count(static_cast<std::size_t>(std::max(alphabet, n)), 0);
    for (int i = 0; i < n; ++i) ++count[classes[i]];
    for (int c = 1; c < alphabet; ++c) count[c] += count[c - 1];
    for (int i = n - 1; i >= 0; --i) order[--count[classes[i]]] = i;

    std::vector<int> shifted(static_cast<std::size_t>(n));
    std::vector<int> next_classes(static_cast<std::size_t>(n));
    int class_count = alphabet;
    for (int half = 1; half < n; half *= 2) {
        for (int i = 0; i < n; ++i) shifted[i] = (order[i] - half + n) % n;
        std::fill(count.begin(), count.begin() + class_count, 0);
        for (int i = 0; i < n; ++i) ++count[classes[shifted[i]]];
        for (int c = 1; c < class_count; ++c) count[c] += count[c - 1];
        for (int i = n - 1; i >= 0; --i) order[--count[classes[shifted[i]]]] = shifted[i];
        next_classes[order[0]] = 0;
        class_count = 1;
        for (int i = 1; i < n; ++i) {
            const int a = order[i];
            const int b = order[i - 1];
            if (classes[a] != classes[b] || classes[(a + half) % n] != classes[(b + half) % n]) ++class_count;
            next_classes[a] = class_count - 1;
        }
        classes.swap(next_classes);
        if (class_count == n) break;
    }
    order.erase(order.begin());
    return order;
}

inline std::vector<int> suffix_array(std::string_view s) {
    return suffix_array(std::vector<int>(s.begin(), s.end()));
}

// Kasai: lcp[i] = longest common prefix of the suffixes sa[i] and sa[i + 1], O(n).
template <class Sequence>
std::vector<int> lcp_array(const Sequence& s, const std::vector<int>& sa) {
    const int n = static_cast<int>(sa.size());
    std::vector<int> rank(sa.size());
    for (int i = 0; i < n; ++i) rank[sa[i]] = i;
    std::vector<int> lcp(static_cast<std::size_t>(std::max(0, n - 1)), 0);
    for (int i = 0, k = 0; i < n; ++i) {
        if (rank[i] == n - 1) {
            k = 0;
            continue;
        }
        const int j = sa[rank[i] + 1];
        while (i + k < n && j + k < n && s[i + k] == s[j + k]) ++k;
        lcp[rank[i]] = k;
        if (k > 0) --k;
    }
    return lcp;
}

// Number of distinct non-empty substrings: n(n + 1)/2 − Σ lcp.
inline long long count_distinct_substrings(std::string_view s) {
    const std::vector<int> sa = suffix_array(s);
    const std::vector<int> lcp = lcp_array(s, sa);
    const long long n = static_cast<long long>(s.size());
    long long total = n * (n + 1) / 2;
    for (int x : lcp) total -= x;
    return total;
}

// The k-th (1-based) distinct substring in lexicographic order; empty if k is too large.
inline std::string kth_distinct_substring(std::string_view s, long long k) {
    const std::vector<int> sa = suffix_array(s);
    const std::vector<int> lcp = lcp_array(s, sa);
    const int n = static_cast<int>(s.size());
    for (int i = 0; i < n; ++i) {
        const int shared = i == 0 ? 0 : lcp[i - 1];
        const long long fresh = n - sa[i] - shared;
        if (k <= fresh) return std::string(s.substr(static_cast<std::size_t>(sa[i]), static_cast<std::size_t>(shared + k)));
        k -= fresh;
    }
    return {};
}

// Number of occurrences of pattern in s: two binary searches over the suffix array.
inline int count_occurrences(std::string_view s, const std::vector<int>& sa, std::string_view pattern) {
    const auto prefix_of = [&](int start) { return s.substr(static_cast<std::size_t>(start), pattern.size()); };
    const auto low = std::lower_bound(sa.begin(), sa.end(), pattern, [&](int start, std::string_view p) { return prefix_of(start) < p; });
    const auto high = std::upper_bound(sa.begin(), sa.end(), pattern, [&](std::string_view p, int start) { return p < prefix_of(start); });
    return static_cast<int>(high - low);
}

// Length of the longest common substring of a and b, via the suffix array of a + separator + b.
inline int longest_common_substring(std::string_view a, std::string_view b) {
    std::vector<int> joined;
    for (char c : a) joined.push_back(static_cast<unsigned char>(c));
    joined.push_back(-1);
    for (char c : b) joined.push_back(static_cast<unsigned char>(c));
    const std::vector<int> sa = suffix_array(joined);
    const std::vector<int> lcp = lcp_array(joined, sa);
    const int split = static_cast<int>(a.size());
    int best = 0;
    for (std::size_t i = 0; i + 1 < sa.size(); ++i) {
        if ((sa[i] < split) != (sa[i + 1] < split)) best = std::max(best, lcp[i]);
    }
    return best;
}

}
