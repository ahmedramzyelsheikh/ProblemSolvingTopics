#pragma once

#include <algorithm>
#include <cstddef>
#include <functional>
#include <stdexcept>
#include <tuple>
#include <utility>
#include <vector>

namespace ps::linear_ds {

template <class T, class Before = std::less<T>>
class BinaryHeap {
public:
    BinaryHeap() = default;

    explicit BinaryHeap(std::vector<T> values, Before before = Before{}) : data_(std::move(values)), before_(before) {
        for (std::size_t i = data_.size() / 2; i-- > 0;) sift_down(i);
    }

    std::size_t size() const { return data_.size(); }
    bool empty() const { return data_.empty(); }

    const T& top() const {
        if (data_.empty()) throw std::out_of_range("empty heap");
        return data_.front();
    }

    void push(T value) {
        data_.push_back(std::move(value));
        sift_up(data_.size() - 1);
    }

    T pop() {
        if (data_.empty()) throw std::out_of_range("empty heap");
        std::swap(data_.front(), data_.back());
        T value = std::move(data_.back());
        data_.pop_back();
        if (!data_.empty()) sift_down(0);
        return value;
    }

    const std::vector<T>& raw() const { return data_; }

private:
    std::vector<T> data_;
    Before before_{};

    void sift_up(std::size_t i) {
        while (i > 0) {
            const std::size_t parent = (i - 1) / 2;
            if (!before_(data_[i], data_[parent])) return;
            std::swap(data_[i], data_[parent]);
            i = parent;
        }
    }

    void sift_down(std::size_t i) {
        const std::size_t n = data_.size();
        while (true) {
            std::size_t best = i;
            const std::size_t left = 2 * i + 1;
            const std::size_t right = left + 1;
            if (left < n && before_(data_[left], data_[best])) best = left;
            if (right < n && before_(data_[right], data_[best])) best = right;
            if (best == i) return;
            std::swap(data_[i], data_[best]);
            i = best;
        }
    }
};

inline std::vector<long long> k_largest(const std::vector<long long>& a, std::size_t k) {
    BinaryHeap<long long> smallest_of_best;
    for (long long x : a) {
        if (smallest_of_best.size() < k) {
            smallest_of_best.push(x);
        } else if (k > 0 && x > smallest_of_best.top()) {
            smallest_of_best.pop();
            smallest_of_best.push(x);
        }
    }
    std::vector<long long> result;
    while (!smallest_of_best.empty()) result.push_back(smallest_of_best.pop());
    std::reverse(result.begin(), result.end());
    return result;
}

inline std::vector<long long> merge_k_sorted(const std::vector<std::vector<long long>>& lists) {
    using Entry = std::tuple<long long, std::size_t, std::size_t>;
    BinaryHeap<Entry> heap;
    for (std::size_t i = 0; i < lists.size(); ++i) {
        if (!lists[i].empty()) heap.push({lists[i][0], i, 0});
    }
    std::vector<long long> merged;
    while (!heap.empty()) {
        const auto [value, list, index] = heap.pop();
        merged.push_back(value);
        if (index + 1 < lists[list].size()) heap.push({lists[list][index + 1], list, index + 1});
    }
    return merged;
}

class RunningMedian {
public:
    void add(long long x) {
        if (lower_.empty() || x <= lower_.top()) {
            lower_.push(x);
        } else {
            upper_.push(x);
        }
        if (lower_.size() > upper_.size() + 1) upper_.push(lower_.pop());
        if (upper_.size() > lower_.size()) lower_.push(upper_.pop());
    }

    long long lower_median() const {
        if (lower_.empty()) throw std::out_of_range("no values");
        return lower_.top();
    }

    double median() const {
        if (lower_.empty()) throw std::out_of_range("no values");
        if (lower_.size() > upper_.size()) return static_cast<double>(lower_.top());
        return (static_cast<double>(lower_.top()) + static_cast<double>(upper_.top())) / 2.0;
    }

    std::size_t size() const { return lower_.size() + upper_.size(); }

private:
    BinaryHeap<long long, std::greater<long long>> lower_;
    BinaryHeap<long long> upper_;
};

inline long long min_merge_cost(const std::vector<long long>& sizes) {
    BinaryHeap<long long> heap(sizes);
    long long total = 0;
    while (heap.size() > 1) {
        const long long a = heap.pop();
        const long long b = heap.pop();
        total += a + b;
        heap.push(a + b);
    }
    return total;
}

}
