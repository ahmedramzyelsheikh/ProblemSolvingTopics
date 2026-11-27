#pragma once

#include <algorithm>
#include <climits>
#include <functional>
#include <queue>
#include <vector>

namespace ps::dp {

class SlopeTrick {
public:
    long long min_value() const { return min_value_; }

    void add_constant(long long c) { min_value_ += c; }

    void add_x_minus_a(long long a) {
        min_value_ += std::max(0LL, top_left() - a);
        push_left(a);
        push_right(pop_left());
    }

    void add_a_minus_x(long long a) {
        min_value_ += std::max(0LL, a - top_right());
        push_right(a);
        push_left(pop_right());
    }

    void add_abs(long long a) {
        add_x_minus_a(a);
        add_a_minus_x(a);
    }

    void clear_right() { right_ = {}; }

    void clear_left() { left_ = {}; }

    void shift(long long a) {
        add_left_ += a;
        add_right_ += a;
    }

    long long evaluate(long long x) const {
        long long value = min_value_;
        auto left = left_;
        while (!left.empty()) {
            value += std::max(0LL, left.top() + add_left_ - x);
            left.pop();
        }
        auto right = right_;
        while (!right.empty()) {
            value += std::max(0LL, x - (right.top() + add_right_));
            right.pop();
        }
        return value;
    }

private:
    static constexpr long long kInfinity = LLONG_MAX / 4;

    long long top_left() const { return left_.empty() ? -kInfinity : left_.top() + add_left_; }
    long long top_right() const { return right_.empty() ? kInfinity : right_.top() + add_right_; }
    void push_left(long long a) { left_.push(a - add_left_); }
    void push_right(long long a) { right_.push(a - add_right_); }

    long long pop_left() {
        const long long value = top_left();
        if (!left_.empty()) left_.pop();
        return value;
    }

    long long pop_right() {
        const long long value = top_right();
        if (!right_.empty()) right_.pop();
        return value;
    }

    long long min_value_ = 0;
    long long add_left_ = 0;
    long long add_right_ = 0;
    std::priority_queue<long long> left_;
    std::priority_queue<long long, std::vector<long long>, std::greater<>> right_;
};

inline long long min_cost_non_decreasing(const std::vector<long long>& a) {
    SlopeTrick f;
    for (long long x : a) {
        f.add_abs(x);
        f.clear_right();
    }
    return f.min_value();
}

inline long long min_cost_strictly_increasing(const std::vector<long long>& a) {
    std::vector<long long> shifted(a.size());
    for (std::size_t i = 0; i < a.size(); ++i) shifted[i] = a[i] - static_cast<long long>(i);
    return min_cost_non_decreasing(shifted);
}

}
