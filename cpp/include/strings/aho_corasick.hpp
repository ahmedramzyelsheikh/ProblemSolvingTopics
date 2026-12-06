#pragma once

#include <string_view>
#include <utility>
#include <vector>

namespace ps::strings {

// Aho–Corasick automaton over the letters first .. first + alphabet − 1.
// add() every pattern, then build(); after that go() is a full transition function.
class AhoCorasick {
public:
    explicit AhoCorasick(int alphabet = 26, char first = 'a') : alphabet_(alphabet), first_(first) { new_node(); }

    int add(std::string_view pattern) {
        int v = 0;
        for (char ch : pattern) {
            const int c = ch - first_;
            if (next_[v][c] == -1) {
                const int created = new_node();
                next_[v][c] = created;
                depth_[created] = depth_[v] + 1;
            }
            v = next_[v][c];
        }
        ends_[v].push_back(static_cast<int>(node_of_.size()));
        node_of_.push_back(v);
        return static_cast<int>(node_of_.size()) - 1;
    }

    // Suffix links, dictionary links and the completed transitions, in BFS order.
    void build() {
        order_.assign(1, 0);
        link_[0] = 0;
        for (std::size_t head = 0; head < order_.size(); ++head) {
            const int v = order_[head];
            matches_[v] = static_cast<long long>(ends_[v].size()) + (v == 0 ? 0 : matches_[link_[v]]);
            dictionary_[v] = v == 0 ? -1 : (ends_[link_[v]].empty() ? dictionary_[link_[v]] : link_[v]);
            for (int c = 0; c < alphabet_; ++c) {
                const int u = next_[v][c];
                if (u == -1) {
                    next_[v][c] = v == 0 ? 0 : next_[link_[v]][c];
                } else {
                    link_[u] = v == 0 ? 0 : next_[link_[v]][c];
                    order_.push_back(u);
                }
            }
        }
    }

    int size() const { return static_cast<int>(next_.size()); }
    int go(int state, char ch) const { return next_[state][ch - first_]; }
    int link(int state) const { return link_[state]; }

    // Number of patterns (with multiplicity) that end at this state, i.e. are suffixes of its string.
    long long matches(int state) const { return matches_[state]; }

    // occurrences[id] = number of occurrences of pattern id in text.
    std::vector<long long> count_occurrences(std::string_view text) const {
        std::vector<long long> visits(next_.size(), 0);
        int v = 0;
        for (char ch : text) {
            v = go(v, ch);
            ++visits[v];
        }
        for (std::size_t i = order_.size(); i-- > 1;) visits[link_[order_[i]]] += visits[order_[i]];
        std::vector<long long> occurrences(node_of_.size());
        for (std::size_t id = 0; id < node_of_.size(); ++id) occurrences[id] = visits[node_of_[id]];
        return occurrences;
    }

    // Every occurrence as (start position, pattern id), in order of the end position.
    std::vector<std::pair<int, int>> find_all(std::string_view text) const {
        std::vector<std::pair<int, int>> found;
        int v = 0;
        for (int i = 0; i < static_cast<int>(text.size()); ++i) {
            v = go(v, text[i]);
            for (int u = ends_[v].empty() ? dictionary_[v] : v; u > 0; u = dictionary_[u]) {
                for (int id : ends_[u]) found.emplace_back(i - depth_[u] + 1, id);
            }
        }
        return found;
    }

private:
    int new_node() {
        next_.emplace_back(static_cast<std::size_t>(alphabet_), -1);
        link_.push_back(0);
        dictionary_.push_back(-1);
        depth_.push_back(0);
        matches_.push_back(0);
        ends_.emplace_back();
        return static_cast<int>(next_.size()) - 1;
    }

    int alphabet_;
    char first_;
    std::vector<std::vector<int>> next_;
    std::vector<int> link_;
    std::vector<int> dictionary_;
    std::vector<int> depth_;
    std::vector<long long> matches_;
    std::vector<std::vector<int>> ends_;
    std::vector<int> node_of_;
    std::vector<int> order_;
};

}
