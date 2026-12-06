#pragma once

#include <string>
#include <string_view>
#include <vector>

namespace ps::strings {

// Palindromic tree (eertree): one node per distinct palindrome of the string read so far.
// Node 0 is the imaginary root of length −1, node 1 the empty palindrome; every other node is a palindrome.
class PalindromicTree {
public:
    explicit PalindromicTree(int alphabet = 26, char first = 'a') : alphabet_(alphabet), first_(first) {
        new_node(-1, 0, -1);
        new_node(0, 0, -1);
    }

    // Appends ch; returns true if a new distinct palindrome appeared.
    bool add(char ch) {
        const int c = ch - first_;
        const int position = static_cast<int>(text_.size());
        text_.push_back(c);
        const int parent = palindromic_suffix_extendable(last_, position, c);
        bool created = false;
        if (next_[parent][c] < 0) {
            const int length = len_[parent] + 2;
            const int link = length == 1 ? 1 : next_[palindromic_suffix_extendable(link_[parent], position, c)][c];
            const int node = new_node(length, link, position);
            depth_[node] = depth_[link] + 1;
            next_[parent][c] = node;
            created = true;
        }
        last_ = next_[parent][c];
        ++count_[last_];
        longest_suffix_.push_back(len_[last_]);
        suffix_count_.push_back(depth_[last_]);
        return created;
    }

    int size() const { return static_cast<int>(len_.size()); }
    int distinct_palindromes() const { return size() - 2; }
    int len(int node) const { return len_[node]; }
    int link(int node) const { return link_[node]; }
    int last() const { return last_; }

    // The palindrome of a node (nodes 2 .. size − 1).
    std::string palindrome(int node) const {
        std::string result;
        for (int i = first_end_[node] - len_[node] + 1; i <= first_end_[node]; ++i) result += static_cast<char>(first_ + text_[i]);
        return result;
    }

    // occurrences[node] = how many times the node's palindrome occurs in the whole string.
    std::vector<long long> occurrences() const {
        std::vector<long long> total = count_;
        for (int node = size() - 1; node >= 2; --node) total[link_[node]] += total[node];
        return total;
    }

    // For every position i: the length of the longest palindrome ending at i.
    const std::vector<int>& longest_suffix_palindromes() const { return longest_suffix_; }

    // For every position i: the number of palindromes ending at i.
    const std::vector<int>& palindromes_ending_at() const { return suffix_count_; }

private:
    int new_node(int length, int link, int first_end) {
        len_.push_back(length);
        link_.push_back(link);
        first_end_.push_back(first_end);
        count_.push_back(0);
        depth_.push_back(0);
        next_.emplace_back(static_cast<std::size_t>(alphabet_), -1);
        return static_cast<int>(len_.size()) - 1;
    }

    // Walks suffix links from v to the longest palindromic suffix X with c X c ending at position.
    int palindromic_suffix_extendable(int v, int position, int c) const {
        while (true) {
            const int before = position - 1 - len_[v];
            if (before >= 0 && text_[before] == c) return v;
            v = link_[v];
        }
    }

    int alphabet_;
    char first_;
    int last_ = 1;
    std::vector<int> text_;
    std::vector<int> len_;
    std::vector<int> link_;
    std::vector<int> first_end_;
    std::vector<long long> count_;
    std::vector<int> depth_;
    std::vector<std::vector<int>> next_;
    std::vector<int> longest_suffix_;
    std::vector<int> suffix_count_;
};

}
