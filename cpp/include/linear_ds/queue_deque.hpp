#pragma once

#include <algorithm>
#include <cstddef>
#include <memory>
#include <stdexcept>
#include <utility>
#include <vector>

namespace ps::linear_ds {

template <class T>
class RingDeque {
public:
    std::size_t size() const { return size_; }
    bool empty() const { return size_ == 0; }
    std::size_t capacity() const { return capacity_; }

    void push_back(T value) {
        grow_if_full();
        data_[(head_ + size_) % capacity_] = std::move(value);
        ++size_;
    }

    void push_front(T value) {
        grow_if_full();
        head_ = (head_ + capacity_ - 1) % capacity_;
        data_[head_] = std::move(value);
        ++size_;
    }

    T pop_front() {
        if (size_ == 0) throw std::out_of_range("empty deque");
        T value = std::move(data_[head_]);
        head_ = (head_ + 1) % capacity_;
        --size_;
        return value;
    }

    T pop_back() {
        if (size_ == 0) throw std::out_of_range("empty deque");
        --size_;
        return std::move(data_[(head_ + size_) % capacity_]);
    }

    T& front() {
        if (size_ == 0) throw std::out_of_range("empty deque");
        return data_[head_];
    }

    T& back() {
        if (size_ == 0) throw std::out_of_range("empty deque");
        return data_[(head_ + size_ - 1) % capacity_];
    }

    T& operator[](std::size_t index) { return data_[(head_ + index) % capacity_]; }

private:
    std::unique_ptr<T[]> data_;
    std::size_t capacity_ = 0;
    std::size_t head_ = 0;
    std::size_t size_ = 0;

    void grow_if_full() {
        if (size_ < capacity_) return;
        const std::size_t bigger = capacity_ == 0 ? 4 : capacity_ * 2;
        std::unique_ptr<T[]> fresh(new T[bigger]);
        for (std::size_t i = 0; i < size_; ++i) fresh[i] = std::move(data_[(head_ + i) % capacity_]);
        data_ = std::move(fresh);
        capacity_ = bigger;
        head_ = 0;
    }
};

template <class T>
class QueueFromStacks {
public:
    void push(T value) { in_.push_back(std::move(value)); }

    T pop() {
        refill();
        T value = std::move(out_.back());
        out_.pop_back();
        return value;
    }

    const T& front() {
        refill();
        return out_.back();
    }

    std::size_t size() const { return in_.size() + out_.size(); }
    bool empty() const { return size() == 0; }
    std::size_t transfers() const { return transfers_; }

private:
    std::vector<T> in_;
    std::vector<T> out_;
    std::size_t transfers_ = 0;

    void refill() {
        if (!out_.empty()) return;
        if (in_.empty()) throw std::out_of_range("empty queue");
        while (!in_.empty()) {
            out_.push_back(std::move(in_.back()));
            in_.pop_back();
            ++transfers_;
        }
    }
};

class MinQueue {
public:
    void push(long long value) {
        const long long minimum = in_.empty() ? value : std::min(value, in_.back().second);
        in_.emplace_back(value, minimum);
    }

    long long pop() {
        refill();
        const long long value = out_.back().first;
        out_.pop_back();
        return value;
    }

    long long min() const {
        if (in_.empty() && out_.empty()) throw std::out_of_range("empty queue");
        if (in_.empty()) return out_.back().second;
        if (out_.empty()) return in_.back().second;
        return std::min(in_.back().second, out_.back().second);
    }

    std::size_t size() const { return in_.size() + out_.size(); }

private:
    std::vector<std::pair<long long, long long>> in_;
    std::vector<std::pair<long long, long long>> out_;

    void refill() {
        if (!out_.empty()) return;
        if (in_.empty()) throw std::out_of_range("empty queue");
        while (!in_.empty()) {
            const long long value = in_.back().first;
            in_.pop_back();
            const long long minimum = out_.empty() ? value : std::min(value, out_.back().second);
            out_.emplace_back(value, minimum);
        }
    }
};

inline std::vector<int> josephus_order(int n, int k) {
    if (n < 0 || k <= 0) throw std::invalid_argument("need n >= 0 and k > 0");
    RingDeque<int> circle;
    for (int i = 1; i <= n; ++i) circle.push_back(i);
    std::vector<int> order;
    order.reserve(static_cast<std::size_t>(n));
    while (!circle.empty()) {
        const int skips = static_cast<int>((static_cast<std::size_t>(k) - 1) % circle.size());
        for (int s = 0; s < skips; ++s) circle.push_back(circle.pop_front());
        order.push_back(circle.pop_front());
    }
    return order;
}

}
