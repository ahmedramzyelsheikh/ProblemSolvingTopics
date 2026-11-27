#pragma once

#include <algorithm>
#include <climits>
#include <cstddef>
#include <queue>
#include <stdexcept>
#include <tuple>
#include <utility>
#include <vector>

#include "trees/tree_traversal.hpp"

namespace ps::advanced_trees {

using trees::Adjacency;

class CentroidDecomposition {
public:
    explicit CentroidDecomposition(const Adjacency& adjacency) {
        const std::size_t n = adjacency.size();
        parent_.assign(n, -1);
        level_.assign(n, 0);
        ancestors_.assign(n, {});
        if (n == 0) return;
        std::vector<char> removed(n, 0);
        std::vector<int> local_parent(n, -1);
        std::vector<int> size(n, 0);
        std::vector<int> dist(n, 0);
        std::vector<std::tuple<int, int, int>> pending{{0, -1, 0}};
        std::vector<int> component;
        while (!pending.empty()) {
            const auto [start, centroid_parent, level] = pending.back();
            pending.pop_back();
            component.assign(1, start);
            local_parent[start] = -1;
            for (std::size_t i = 0; i < component.size(); ++i) {
                const int v = component[i];
                size[v] = 1;
                for (int c : adjacency[v]) {
                    if (!removed[c] && c != local_parent[v]) {
                        local_parent[c] = v;
                        component.push_back(c);
                    }
                }
            }
            for (std::size_t i = component.size(); i-- > 1;) size[local_parent[component[i]]] += size[component[i]];
            const int total = static_cast<int>(component.size());
            int centroid = start;
            for (bool moved = true; moved;) {
                moved = false;
                for (int c : adjacency[centroid]) {
                    if (!removed[c] && c != local_parent[centroid] && size[c] * 2 > total) {
                        centroid = c;
                        moved = true;
                        break;
                    }
                }
            }
            parent_[centroid] = centroid_parent;
            level_[centroid] = level;
            if (centroid_parent < 0) root_ = centroid;
            std::queue<int> bfs;
            bfs.push(centroid);
            dist[centroid] = 0;
            local_parent[centroid] = -1;
            while (!bfs.empty()) {
                const int u = bfs.front();
                bfs.pop();
                ancestors_[u].push_back({centroid, dist[u]});
                for (int c : adjacency[u]) {
                    if (!removed[c] && c != local_parent[u]) {
                        local_parent[c] = u;
                        dist[c] = dist[u] + 1;
                        bfs.push(c);
                    }
                }
            }
            removed[centroid] = 1;
            for (int c : adjacency[centroid]) {
                if (!removed[c]) pending.push_back({c, centroid, level + 1});
            }
        }
    }

    int root() const { return root_; }
    int parent(int v) const { return parent_[v]; }
    int level(int v) const { return level_[v]; }
    const std::vector<std::pair<int, int>>& ancestors(int v) const { return ancestors_[v]; }

private:
    std::vector<int> parent_;
    std::vector<int> level_;
    std::vector<std::vector<std::pair<int, int>>> ancestors_;
    int root_ = -1;
};

inline long long count_paths_of_length(const Adjacency& adjacency, int length) {
    if (length < 1) throw std::invalid_argument("length must be positive");
    const std::size_t n = adjacency.size();
    const CentroidDecomposition decomposition(adjacency);
    std::vector<std::vector<long long>> whole(n);
    std::vector<std::vector<long long>> inner(n);
    const auto bump = [](std::vector<long long>& counts, int d) {
        if (counts.size() <= static_cast<std::size_t>(d)) counts.resize(static_cast<std::size_t>(d) + 1, 0);
        ++counts[static_cast<std::size_t>(d)];
    };
    for (std::size_t u = 0; u < n; ++u) {
        const auto& list = decomposition.ancestors(static_cast<int>(u));
        for (std::size_t i = 0; i < list.size(); ++i) {
            bump(whole[list[i].first], list[i].second);
            if (i + 1 < list.size()) bump(inner[list[i + 1].first], list[i].second);
        }
    }
    const auto pairs = [length](const std::vector<long long>& counts) {
        long long total = 0;
        const int size = static_cast<int>(counts.size());
        for (int d = std::max(0, length - size + 1); d < size && d <= length; ++d) total += counts[d] * counts[length - d];
        return total;
    };
    long long ordered = 0;
    for (std::size_t c = 0; c < n; ++c) ordered += pairs(whole[c]) - pairs(inner[c]);
    return ordered / 2;
}

class NearestMarked {
public:
    explicit NearestMarked(const Adjacency& adjacency) : decomposition_(adjacency), best_(adjacency.size(), INT_MAX) {}

    void mark(int v) {
        for (const auto& [c, d] : decomposition_.ancestors(v)) best_[c] = std::min(best_[c], d);
    }

    int nearest(int v) const {
        long long answer = INT_MAX;
        for (const auto& [c, d] : decomposition_.ancestors(v)) {
            if (best_[c] != INT_MAX) answer = std::min<long long>(answer, static_cast<long long>(best_[c]) + d);
        }
        return answer == INT_MAX ? -1 : static_cast<int>(answer);
    }

private:
    CentroidDecomposition decomposition_;
    std::vector<int> best_;
};

}
