#pragma once

#include <array>
#include <cstddef>
#include <stdexcept>
#include <string_view>
#include <vector>

namespace ps::trees {

class Trie {
public:
    Trie() : nodes_(1) {}

    void insert(std::string_view word) {
        std::size_t u = 0;
        ++nodes_[u].pass;
        for (char c : word) {
            const std::size_t letter = index_of(c);
            if (nodes_[u].next[letter] < 0) {
                nodes_[u].next[letter] = static_cast<int>(nodes_.size());
                nodes_.emplace_back();
            }
            u = static_cast<std::size_t>(nodes_[u].next[letter]);
            ++nodes_[u].pass;
        }
        ++nodes_[u].end;
    }

    bool erase(std::string_view word) {
        if (count(word) == 0) return false;
        std::size_t u = 0;
        --nodes_[u].pass;
        for (char c : word) {
            u = static_cast<std::size_t>(nodes_[u].next[index_of(c)]);
            --nodes_[u].pass;
        }
        --nodes_[u].end;
        return true;
    }

    int count(std::string_view word) const {
        const int u = walk(word);
        return u < 0 ? 0 : nodes_[static_cast<std::size_t>(u)].end;
    }

    int count_prefix(std::string_view prefix) const {
        const int u = walk(prefix);
        return u < 0 ? 0 : nodes_[static_cast<std::size_t>(u)].pass;
    }

    std::size_t node_count() const { return nodes_.size(); }

private:
    struct Node {
        Node() { next.fill(-1); }
        std::array<int, 26> next;
        int pass = 0;
        int end = 0;
    };

    static std::size_t index_of(char c) {
        if (c < 'a' || c > 'z') throw std::invalid_argument("only lowercase letters are supported");
        return static_cast<std::size_t>(c - 'a');
    }

    int walk(std::string_view s) const {
        int u = 0;
        for (char c : s) {
            u = nodes_[static_cast<std::size_t>(u)].next[index_of(c)];
            if (u < 0) return -1;
        }
        return u;
    }

    std::vector<Node> nodes_;
};

}
