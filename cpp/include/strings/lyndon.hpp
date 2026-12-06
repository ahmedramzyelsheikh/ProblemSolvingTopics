#pragma once

#include <string>
#include <string_view>
#include <vector>

namespace ps::strings {

// A Lyndon word is non-empty and strictly smaller than all of its proper suffixes (equivalently, its rotations).
inline bool is_lyndon(std::string_view s) {
    if (s.empty()) return false;
    for (std::size_t i = 1; i < s.size(); ++i) {
        if (s.substr(i) <= s) return false;
    }
    return true;
}

// Duval's algorithm: the unique factorisation s = w1 w2 … wk into Lyndon words with w1 ≥ w2 ≥ … ≥ wk, in O(n).
inline std::vector<std::string> lyndon_factorization(std::string_view s) {
    std::vector<std::string> factors;
    const std::size_t n = s.size();
    std::size_t i = 0;
    while (i < n) {
        std::size_t j = i + 1;
        std::size_t k = i;
        while (j < n && s[k] <= s[j]) {
            k = s[k] < s[j] ? i : k + 1;
            ++j;
        }
        while (i <= k) {
            factors.emplace_back(s.substr(i, j - k));
            i += j - k;
        }
    }
    return factors;
}

// All Lyndon words of length 1 .. n over the letters 0 .. k − 1 in lexicographic order (Duval's generation).
inline std::vector<std::vector<int>> lyndon_words(int k, int n) {
    std::vector<std::vector<int>> words;
    if (k <= 0 || n <= 0) return words;
    std::vector<int> w{0};
    while (!w.empty()) {
        words.push_back(w);
        const std::size_t m = w.size();
        while (w.size() < static_cast<std::size_t>(n)) w.push_back(w[w.size() - m]);
        while (!w.empty() && w.back() == k - 1) w.pop_back();
        if (!w.empty()) ++w.back();
    }
    return words;
}

// De Bruijn sequence B(k, n): a cyclic sequence of length kⁿ containing every length-n word over 0 .. k − 1 once.
// It is the concatenation, in lexicographic order, of the Lyndon words whose length divides n.
inline std::vector<int> de_bruijn(int k, int n) {
    std::vector<int> sequence;
    for (const auto& word : lyndon_words(k, n)) {
        if (n % static_cast<int>(word.size()) == 0) sequence.insert(sequence.end(), word.begin(), word.end());
    }
    return sequence;
}

}
