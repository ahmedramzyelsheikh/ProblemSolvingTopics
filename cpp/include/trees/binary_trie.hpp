#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <vector>

namespace ps::trees {

class BinaryTrie {
public:
    explicit BinaryTrie(int bits = 30) : bits_(bits), nodes_(1) {
        if (bits < 1 || bits > 63) throw std::invalid_argument("bits must be in [1, 63]");
    }

    void insert(std::uint64_t x) {
        check(x);
        std::size_t u = 0;
        ++nodes_[u].count;
        for (int bit = bits_ - 1; bit >= 0; --bit) {
            const std::size_t b = (x >> bit) & 1;
            if (nodes_[u].child[b] < 0) {
                nodes_[u].child[b] = static_cast<int>(nodes_.size());
                nodes_.emplace_back();
            }
            u = static_cast<std::size_t>(nodes_[u].child[b]);
            ++nodes_[u].count;
        }
    }

    bool contains(std::uint64_t x) const {
        check(x);
        std::size_t u = 0;
        for (int bit = bits_ - 1; bit >= 0; --bit) {
            const int next = nodes_[u].child[(x >> bit) & 1];
            if (next < 0 || nodes_[static_cast<std::size_t>(next)].count == 0) return false;
            u = static_cast<std::size_t>(next);
        }
        return true;
    }

    bool erase(std::uint64_t x) {
        if (!contains(x)) return false;
        std::size_t u = 0;
        --nodes_[u].count;
        for (int bit = bits_ - 1; bit >= 0; --bit) {
            u = static_cast<std::size_t>(nodes_[u].child[(x >> bit) & 1]);
            --nodes_[u].count;
        }
        return true;
    }

    std::size_t size() const { return static_cast<std::size_t>(nodes_[0].count); }

    std::uint64_t max_xor(std::uint64_t x) const { return extreme_xor(x, true); }
    std::uint64_t min_xor(std::uint64_t x) const { return extreme_xor(x, false); }

    std::size_t count_xor_less(std::uint64_t x, std::uint64_t limit) const {
        check(x);
        if (limit >> bits_) return size();
        std::size_t total = 0;
        int u = 0;
        for (int bit = bits_ - 1; bit >= 0 && u >= 0; --bit) {
            const std::size_t xb = (x >> bit) & 1;
            const auto& node = nodes_[static_cast<std::size_t>(u)];
            if ((limit >> bit) & 1) {
                if (node.child[xb] >= 0) total += static_cast<std::size_t>(nodes_[static_cast<std::size_t>(node.child[xb])].count);
                u = node.child[xb ^ 1];
            } else {
                u = node.child[xb];
            }
        }
        return total;
    }

private:
    struct Node {
        std::array<int, 2> child{-1, -1};
        int count = 0;
    };

    void check(std::uint64_t x) const {
        if (x >> bits_) throw std::out_of_range("value has more bits than the trie");
    }

    std::uint64_t extreme_xor(std::uint64_t x, bool maximise) const {
        check(x);
        if (size() == 0) throw std::out_of_range("the trie is empty");
        std::uint64_t result = 0;
        std::size_t u = 0;
        for (int bit = bits_ - 1; bit >= 0; --bit) {
            const std::size_t wanted = ((x >> bit) & 1) ^ (maximise ? 1 : 0);
            const int preferred = nodes_[u].child[wanted];
            if (preferred >= 0 && nodes_[static_cast<std::size_t>(preferred)].count > 0) {
                if (maximise) result |= std::uint64_t{1} << bit;
                u = static_cast<std::size_t>(preferred);
            } else {
                if (!maximise) result |= std::uint64_t{1} << bit;
                u = static_cast<std::size_t>(nodes_[u].child[wanted ^ 1]);
            }
        }
        return result;
    }

    int bits_;
    std::vector<Node> nodes_;
};

}
