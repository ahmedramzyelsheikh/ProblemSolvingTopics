#pragma once

#include <algorithm>
#include <string_view>
#include <vector>

namespace ps::strings {

// The minimal DFA that accepts exactly the substrings of s, over the letters first .. first + alphabet − 1.
// Every state is a class of substrings with the same set of end positions (endpos); state 0 is the empty string.
class SuffixAutomaton {
public:
    explicit SuffixAutomaton(std::string_view s, int alphabet = 26, char first = 'a') : alphabet_(alphabet), first_(first) {
        new_state(0, -1, 0, -1);
        for (char ch : s) extend(ch - first);
        // endpos sizes: every non-clone state contributes one end position to itself and its suffix-link ancestors.
        std::vector<int> order(len_.size());
        for (std::size_t i = 0; i < order.size(); ++i) order[i] = static_cast<int>(i);
        std::sort(order.begin(), order.end(), [&](int a, int b) { return len_[a] > len_[b]; });
        for (int v : order) {
            if (link_[v] >= 0) occurrences_[link_[v]] += occurrences_[v];
        }
    }

    int size() const { return static_cast<int>(len_.size()); }
    int len(int state) const { return len_[state]; }
    int link(int state) const { return link_[state]; }
    int go(int state, char ch) const { return next_[state][ch - first_]; }

    // The state reached by reading pattern from the start, or −1 if pattern is not a substring.
    int find(std::string_view pattern) const {
        int v = 0;
        for (char ch : pattern) {
            v = next_[v][ch - first_];
            if (v < 0) return -1;
        }
        return v;
    }

    bool contains(std::string_view pattern) const { return find(pattern) >= 0; }

    long long count_occurrences(std::string_view pattern) const {
        if (pattern.empty()) return len_[last_] + 1LL;
        const int v = find(pattern);
        return v < 0 ? 0 : occurrences_[v];
    }

    // Start of the first occurrence of pattern, or −1.
    int first_occurrence(std::string_view pattern) const {
        const int v = find(pattern);
        return v < 0 ? -1 : first_end_[v] - static_cast<int>(pattern.size()) + 1;
    }

    // Σ (len(v) − len(link(v))) over all non-root states.
    long long count_distinct_substrings() const {
        long long total = 0;
        for (int v = 1; v < size(); ++v) total += len_[v] - len_[link_[v]];
        return total;
    }

    // Length of the longest substring of t that is also a substring of s.
    int longest_common_substring(std::string_view t) const {
        int v = 0;
        int length = 0;
        int best = 0;
        for (char ch : t) {
            const int c = ch - first_;
            while (v > 0 && next_[v][c] < 0) {
                v = link_[v];
                length = len_[v];
            }
            if (next_[v][c] >= 0) {
                v = next_[v][c];
                ++length;
            }
            best = std::max(best, length);
        }
        return best;
    }

private:
    int new_state(int length, int suffix_link, long long occurrences, int first_end) {
        len_.push_back(length);
        link_.push_back(suffix_link);
        occurrences_.push_back(occurrences);
        first_end_.push_back(first_end);
        next_.emplace_back(static_cast<std::size_t>(alphabet_), -1);
        return static_cast<int>(len_.size()) - 1;
    }

    void extend(int c) {
        const int current = new_state(len_[last_] + 1, 0, 1, len_[last_]);
        int p = last_;
        while (p >= 0 && next_[p][c] < 0) {
            next_[p][c] = current;
            p = link_[p];
        }
        if (p >= 0) {
            const int q = next_[p][c];
            if (len_[p] + 1 == len_[q]) {
                link_[current] = q;
            } else {
                const int clone = new_state(len_[p] + 1, link_[q], 0, first_end_[q]);
                next_[clone] = next_[q];
                while (p >= 0 && next_[p][c] == q) {
                    next_[p][c] = clone;
                    p = link_[p];
                }
                link_[q] = clone;
                link_[current] = clone;
            }
        }
        last_ = current;
    }

    int alphabet_;
    char first_;
    int last_ = 0;
    std::vector<int> len_;
    std::vector<int> link_;
    std::vector<long long> occurrences_;
    std::vector<int> first_end_;
    std::vector<std::vector<int>> next_;
};

}
