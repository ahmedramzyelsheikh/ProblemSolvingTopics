#pragma once

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <numeric>
#include <stdexcept>
#include <utility>
#include <vector>

namespace ps::range_queries {

inline std::vector<int> mo_order(const std::vector<std::pair<int, int>>& queries, int block) {
    std::vector<int> order(queries.size());
    std::iota(order.begin(), order.end(), 0);
    std::sort(order.begin(), order.end(), [&](int a, int b) {
        const auto& [la, ra] = queries[static_cast<std::size_t>(a)];
        const auto& [lb, rb] = queries[static_cast<std::size_t>(b)];
        const int ba = la / block;
        const int bb = lb / block;
        if (ba != bb) return ba < bb;
        return (ba & 1) ? ra > rb : ra < rb;
    });
    return order;
}

inline std::vector<int> compress_values(const std::vector<int>& values, std::vector<int>& sorted) {
    sorted = values;
    std::sort(sorted.begin(), sorted.end());
    sorted.erase(std::unique(sorted.begin(), sorted.end()), sorted.end());
    std::vector<int> ids(values.size());
    for (std::size_t i = 0; i < values.size(); ++i)
        ids[i] = static_cast<int>(std::lower_bound(sorted.begin(), sorted.end(), values[i]) - sorted.begin());
    return ids;
}

inline std::vector<int> distinct_in_ranges(const std::vector<int>& values, const std::vector<std::pair<int, int>>& queries) {
    const int n = static_cast<int>(values.size());
    for (const auto& [l, r] : queries)
        if (l < 0 || r > n || l > r) throw std::out_of_range("invalid range");
    std::vector<int> sorted;
    const auto ids = compress_values(values, sorted);
    const int block = std::max(1, static_cast<int>(n / std::max(1.0, std::sqrt(static_cast<double>(queries.size())))));
    std::vector<int> count(sorted.size(), 0);
    std::vector<int> answer(queries.size());
    int distinct = 0;
    int cur_l = 0;
    int cur_r = 0;
    const auto add = [&](int i) { distinct += count[static_cast<std::size_t>(ids[static_cast<std::size_t>(i)])]++ == 0 ? 1 : 0; };
    const auto remove = [&](int i) { distinct -= --count[static_cast<std::size_t>(ids[static_cast<std::size_t>(i)])] == 0 ? 1 : 0; };
    for (int q : mo_order(queries, block)) {
        const auto [l, r] = queries[static_cast<std::size_t>(q)];
        while (cur_r < r) add(cur_r++);
        while (cur_l > l) add(--cur_l);
        while (cur_r > r) remove(--cur_r);
        while (cur_l < l) remove(cur_l++);
        answer[static_cast<std::size_t>(q)] = distinct;
    }
    return answer;
}

struct MoOperation {
    bool update;
    int first;
    int second;
};

inline std::vector<int> distinct_with_updates(std::vector<int> values, const std::vector<MoOperation>& operations) {
    const int n = static_cast<int>(values.size());
    std::vector<int> all = values;
    for (const auto& op : operations) {
        if (op.update) {
            if (op.first < 0 || op.first >= n) throw std::out_of_range("update position out of range");
            all.push_back(op.second);
        } else if (op.first < 0 || op.second > n || op.first > op.second) {
            throw std::out_of_range("invalid range");
        }
    }
    std::vector<int> sorted;
    compress_values(all, sorted);
    const auto id = [&](int v) { return static_cast<int>(std::lower_bound(sorted.begin(), sorted.end(), v) - sorted.begin()); };
    for (auto& v : values) v = id(v);
    struct Update {
        int position;
        int before;
        int after;
    };
    struct Query {
        int l;
        int r;
        int time;
        int index;
    };
    std::vector<Update> updates;
    std::vector<Query> queries;
    std::vector<int> current = values;
    for (const auto& op : operations) {
        if (op.update) {
            const int after = id(op.second);
            updates.push_back({op.first, current[static_cast<std::size_t>(op.first)], after});
            current[static_cast<std::size_t>(op.first)] = after;
        } else {
            queries.push_back({op.first, op.second, static_cast<int>(updates.size()), static_cast<int>(queries.size())});
        }
    }
    const int block = std::max(1, static_cast<int>(std::cbrt(static_cast<double>(n) * n)));
    std::sort(queries.begin(), queries.end(), [&](const Query& a, const Query& b) {
        if (a.l / block != b.l / block) return a.l / block < b.l / block;
        if (a.r / block != b.r / block) return a.r / block < b.r / block;
        return a.time < b.time;
    });
    std::vector<int> count(sorted.size(), 0);
    std::vector<int> answer(queries.size());
    int distinct = 0;
    int cur_l = 0;
    int cur_r = 0;
    int time = 0;
    const auto add_value = [&](int v) { distinct += count[static_cast<std::size_t>(v)]++ == 0 ? 1 : 0; };
    const auto remove_value = [&](int v) { distinct -= --count[static_cast<std::size_t>(v)] == 0 ? 1 : 0; };
    const auto apply = [&](int position, int value) {
        if (cur_l <= position && position < cur_r) {
            remove_value(values[static_cast<std::size_t>(position)]);
            add_value(value);
        }
        values[static_cast<std::size_t>(position)] = value;
    };
    for (const auto& q : queries) {
        while (time < q.time) {
            apply(updates[static_cast<std::size_t>(time)].position, updates[static_cast<std::size_t>(time)].after);
            ++time;
        }
        while (time > q.time) {
            --time;
            apply(updates[static_cast<std::size_t>(time)].position, updates[static_cast<std::size_t>(time)].before);
        }
        while (cur_r < q.r) add_value(values[static_cast<std::size_t>(cur_r++)]);
        while (cur_l > q.l) add_value(values[static_cast<std::size_t>(--cur_l)]);
        while (cur_r > q.r) remove_value(values[static_cast<std::size_t>(--cur_r)]);
        while (cur_l < q.l) remove_value(values[static_cast<std::size_t>(cur_l++)]);
        answer[static_cast<std::size_t>(q.index)] = distinct;
    }
    return answer;
}

}
