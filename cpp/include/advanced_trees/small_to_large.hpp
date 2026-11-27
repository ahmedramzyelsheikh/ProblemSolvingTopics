#pragma once

#include <cstddef>
#include <set>
#include <utility>
#include <vector>

#include "range_queries/mo.hpp"
#include "trees/tree_traversal.hpp"

namespace ps::advanced_trees {

using trees::Adjacency;

inline std::vector<int> subtree_distinct_counts(const Adjacency& adjacency, const std::vector<int>& colours, int root) {
    const std::size_t n = adjacency.size();
    const auto tree = trees::root_tree(adjacency, root);
    std::vector<std::set<int>> sets(n);
    std::vector<int> answer(n);
    for (std::size_t i = n; i-- > 0;) {
        const int v = tree.preorder[i];
        sets[v].insert(colours[v]);
        answer[v] = static_cast<int>(sets[v].size());
        const int p = tree.parent[v];
        if (p < 0) continue;
        if (sets[p].size() < sets[v].size()) std::swap(sets[p], sets[v]);
        sets[p].insert(sets[v].begin(), sets[v].end());
        std::set<int>().swap(sets[v]);
    }
    return answer;
}

inline std::vector<long long> subtree_mode_sums(const Adjacency& adjacency, const std::vector<int>& colours, int root) {
    const std::size_t n = adjacency.size();
    const auto tree = trees::root_tree(adjacency, root);
    std::vector<int> sorted;
    const auto ids = range_queries::compress_values(colours, sorted);
    std::vector<int> tin(n);
    for (std::size_t i = 0; i < n; ++i) tin[tree.preorder[i]] = static_cast<int>(i);
    std::vector<int> heavy(n, -1);
    for (std::size_t v = 0; v < n; ++v) {
        for (int c : adjacency[v]) {
            if (c == tree.parent[v]) continue;
            if (heavy[v] < 0 || tree.subtree_size[c] > tree.subtree_size[heavy[v]]) heavy[v] = c;
        }
    }
    std::vector<int> count(sorted.size(), 0);
    long long best_count = 0;
    long long best_sum = 0;
    const auto add_vertex = [&](int v) {
        const long long c = ++count[ids[v]];
        if (c > best_count) {
            best_count = c;
            best_sum = colours[v];
        } else if (c == best_count) {
            best_sum += colours[v];
        }
    };
    const auto add_subtree = [&](int v) {
        for (int i = tin[v]; i < tin[v] + tree.subtree_size[v]; ++i) add_vertex(tree.preorder[i]);
    };
    std::vector<long long> answer(n);
    struct Frame {
        int v;
        bool keep;
        int stage;
    };
    std::vector<Frame> stack{{root, true, 0}};
    while (!stack.empty()) {
        const Frame frame = stack.back();
        stack.pop_back();
        const int v = frame.v;
        if (frame.stage == 0) {
            stack.push_back({v, frame.keep, 1});
            for (int c : adjacency[v]) {
                if (c != tree.parent[v] && c != heavy[v]) stack.push_back({c, false, 0});
            }
        } else if (frame.stage == 1) {
            stack.push_back({v, frame.keep, 2});
            if (heavy[v] >= 0) stack.push_back({heavy[v], true, 0});
        } else {
            add_vertex(v);
            for (int c : adjacency[v]) {
                if (c != tree.parent[v] && c != heavy[v]) add_subtree(c);
            }
            answer[v] = best_sum;
            if (!frame.keep) {
                for (int i = tin[v]; i < tin[v] + tree.subtree_size[v]; ++i) --count[ids[tree.preorder[i]]];
                best_count = 0;
                best_sum = 0;
            }
        }
    }
    return answer;
}

}
