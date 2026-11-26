#pragma once

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <limits>
#include <stdexcept>
#include <vector>

namespace ps::range_queries {

class SqrtDecomposition {
public:
    explicit SqrtDecomposition(const std::vector<long long>& values, int block_size = 0) : values_(values) {
        const std::size_t n = values.size();
        block_ = block_size > 0 ? static_cast<std::size_t>(block_size) : std::max<std::size_t>(1, static_cast<std::size_t>(std::sqrt(static_cast<double>(n))));
        const std::size_t blocks = (n + block_ - 1) / block_;
        sum_.assign(blocks, 0);
        min_.assign(blocks, std::numeric_limits<long long>::max());
        lazy_.assign(blocks, 0);
        for (std::size_t b = 0; b < blocks; ++b) rebuild(b);
    }

    int block_size() const { return static_cast<int>(block_); }

    void range_add(int left, int right, long long delta) {
        check(left, right);
        auto l = static_cast<std::size_t>(left);
        const auto r = static_cast<std::size_t>(right);
        if (l == r) return;
        const std::size_t first_block = l / block_;
        const std::size_t last_block = (r - 1) / block_;
        if (first_block == last_block) {
            for (std::size_t i = l; i < r; ++i) values_[i] += delta;
            rebuild(first_block);
            return;
        }
        for (std::size_t i = l; i < (first_block + 1) * block_; ++i) values_[i] += delta;
        rebuild(first_block);
        for (std::size_t b = first_block + 1; b < last_block; ++b) lazy_[b] += delta;
        for (std::size_t i = last_block * block_; i < r; ++i) values_[i] += delta;
        rebuild(last_block);
    }

    long long range_sum(int left, int right) const {
        check(left, right);
        long long total = 0;
        auto l = static_cast<std::size_t>(left);
        const auto r = static_cast<std::size_t>(right);
        while (l < r && l % block_ != 0) total += value(l++);
        while (l + block_ <= r) {
            const std::size_t b = l / block_;
            total += sum_[b] + lazy_[b] * static_cast<long long>(block_);
            l += block_;
        }
        while (l < r) total += value(l++);
        return total;
    }

    long long range_min(int left, int right) const {
        check(left, right);
        if (left == right) throw std::out_of_range("empty range");
        long long best = std::numeric_limits<long long>::max();
        auto l = static_cast<std::size_t>(left);
        const auto r = static_cast<std::size_t>(right);
        while (l < r && l % block_ != 0) best = std::min(best, value(l++));
        while (l + block_ <= r) {
            const std::size_t b = l / block_;
            best = std::min(best, min_[b] + lazy_[b]);
            l += block_;
        }
        while (l < r) best = std::min(best, value(l++));
        return best;
    }

private:
    long long value(std::size_t i) const { return values_[i] + lazy_[i / block_]; }

    void rebuild(std::size_t b) {
        const std::size_t begin = b * block_;
        const std::size_t end = std::min(values_.size(), begin + block_);
        sum_[b] = 0;
        min_[b] = std::numeric_limits<long long>::max();
        for (std::size_t i = begin; i < end; ++i) {
            sum_[b] += values_[i];
            min_[b] = std::min(min_[b], values_[i]);
        }
    }

    void check(int left, int right) const {
        if (left < 0 || right > static_cast<int>(values_.size()) || left > right) throw std::out_of_range("invalid range");
    }

    std::vector<long long> values_;
    std::size_t block_;
    std::vector<long long> sum_;
    std::vector<long long> min_;
    std::vector<long long> lazy_;
};

}
