#pragma once

#include <algorithm>
#include <climits>
#include <deque>
#include <stdexcept>
#include <vector>

namespace ps::dp {

struct Line {
    long long slope;
    long long intercept;
    long long at(long long x) const { return slope * x + intercept; }
};

class LiChaoTree {
public:
    LiChaoTree(long long low, long long high) : low_(low), high_(high) {
        if (low > high) throw std::invalid_argument("empty range");
        nodes_.push_back(Node{});
    }

    void add_line(long long slope, long long intercept) { insert(0, low_, high_, Line{slope, intercept}); }

    long long query(long long x) const {
        if (x < low_ || x > high_) throw std::out_of_range("x outside the range");
        long long best = LLONG_MAX;
        int node = 0;
        long long lo = low_;
        long long hi = high_;
        while (node >= 0) {
            if (nodes_[node].has_line) best = std::min(best, nodes_[node].line.at(x));
            const long long mid = lo + (hi - lo) / 2;
            if (x <= mid) {
                node = nodes_[node].left;
                hi = mid;
            } else {
                node = nodes_[node].right;
                lo = mid + 1;
            }
        }
        return best;
    }

private:
    struct Node {
        Line line{0, 0};
        bool has_line = false;
        int left = -1;
        int right = -1;
    };

    void insert(int node, long long lo, long long hi, Line line) {
        while (true) {
            if (!nodes_[node].has_line) {
                nodes_[node].line = line;
                nodes_[node].has_line = true;
                return;
            }
            const long long mid = lo + (hi - lo) / 2;
            Line& here = nodes_[node].line;
            const bool better_left = line.at(lo) < here.at(lo);
            const bool better_mid = line.at(mid) < here.at(mid);
            if (better_mid) std::swap(here, line);
            if (lo == hi) return;
            if (better_left != better_mid) {
                if (nodes_[node].left < 0) {
                    nodes_[node].left = static_cast<int>(nodes_.size());
                    nodes_.push_back(Node{});
                }
                node = nodes_[node].left;
                hi = mid;
            } else {
                if (nodes_[node].right < 0) {
                    nodes_[node].right = static_cast<int>(nodes_.size());
                    nodes_.push_back(Node{});
                }
                node = nodes_[node].right;
                lo = mid + 1;
            }
        }
    }

    long long low_;
    long long high_;
    std::vector<Node> nodes_;
};

class MonotoneCht {
public:
    void add_line(long long slope, long long intercept) {
        if (!lines_.empty() && slope > lines_.back().slope) throw std::invalid_argument("slopes must be non-increasing");
        const Line line{slope, intercept};
        if (!lines_.empty() && lines_.back().slope == slope) {
            if (lines_.back().intercept <= intercept) return;
            lines_.pop_back();
        }
        while (lines_.size() >= 2 && useless(lines_[lines_.size() - 2], lines_.back(), line)) lines_.pop_back();
        lines_.push_back(line);
        if (pointer_ >= lines_.size()) pointer_ = lines_.size() - 1;
    }

    long long query(long long x) {
        if (lines_.empty()) throw std::logic_error("no lines");
        if (x < last_query_) throw std::invalid_argument("queries must be non-decreasing");
        last_query_ = x;
        while (pointer_ + 1 < lines_.size() && lines_[pointer_ + 1].at(x) <= lines_[pointer_].at(x)) ++pointer_;
        return lines_[pointer_].at(x);
    }

private:
    static bool useless(const Line& a, const Line& b, const Line& c) {
        return static_cast<__int128>(c.intercept - a.intercept) * (a.slope - b.slope) <= static_cast<__int128>(b.intercept - a.intercept) * (a.slope - c.slope);
    }

    std::deque<Line> lines_;
    std::size_t pointer_ = 0;
    long long last_query_ = LLONG_MIN;
};

inline long long frog_min_cost(const std::vector<long long>& heights, long long jump_cost) {
    if (heights.empty()) throw std::invalid_argument("no stones");
    const auto [low, high] = std::minmax_element(heights.begin(), heights.end());
    LiChaoTree tree(*low, *high);
    long long best = 0;
    tree.add_line(-2 * heights[0], heights[0] * heights[0]);
    for (std::size_t j = 1; j < heights.size(); ++j) {
        best = heights[j] * heights[j] + jump_cost + tree.query(heights[j]);
        tree.add_line(-2 * heights[j], best + heights[j] * heights[j]);
    }
    return best;
}

}
