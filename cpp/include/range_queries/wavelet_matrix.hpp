#pragma once

#include <algorithm>
#include <cstddef>
#include <stdexcept>
#include <vector>

namespace ps::range_queries {

class WaveletMatrix {
public:
    explicit WaveletMatrix(std::vector<long long> values) : n_(static_cast<int>(values.size())) {
        long long largest = 0;
        for (long long v : values) {
            if (v < 0) throw std::invalid_argument("values must be non-negative");
            largest = std::max(largest, v);
        }
        bits_ = 1;
        while (bits_ < 62 && (largest >> bits_) != 0) ++bits_;
        zeros_before_.assign(static_cast<std::size_t>(bits_), std::vector<int>(values.size() + 1, 0));
        zero_count_.assign(static_cast<std::size_t>(bits_), 0);
        std::vector<long long> next(values.size());
        for (int level = bits_ - 1; level >= 0; --level) {
            auto& prefix = zeros_before_[static_cast<std::size_t>(level)];
            for (std::size_t i = 0; i < values.size(); ++i) prefix[i + 1] = prefix[i] + (((values[i] >> level) & 1) == 0 ? 1 : 0);
            zero_count_[static_cast<std::size_t>(level)] = prefix.back();
            std::size_t zeros = 0;
            std::size_t ones = static_cast<std::size_t>(prefix.back());
            for (long long v : values) {
                if (((v >> level) & 1) == 0) {
                    next[zeros++] = v;
                } else {
                    next[ones++] = v;
                }
            }
            values.swap(next);
        }
    }

    long long access(int index) const {
        if (index < 0 || index >= n_) throw std::out_of_range("index out of range");
        long long value = 0;
        int i = index;
        for (int level = bits_ - 1; level >= 0; --level) {
            const auto& prefix = zeros_before_[static_cast<std::size_t>(level)];
            if (prefix[static_cast<std::size_t>(i) + 1] - prefix[static_cast<std::size_t>(i)] == 1) {
                i = prefix[static_cast<std::size_t>(i)];
            } else {
                value |= 1LL << level;
                i = zero_count_[static_cast<std::size_t>(level)] + (i - prefix[static_cast<std::size_t>(i)]);
            }
        }
        return value;
    }

    long long kth_smallest(int left, int right, int k) const {
        check(left, right);
        if (k < 0 || k >= right - left) throw std::out_of_range("rank out of range");
        long long value = 0;
        int l = left;
        int r = right;
        for (int level = bits_ - 1; level >= 0; --level) {
            const auto& prefix = zeros_before_[static_cast<std::size_t>(level)];
            const int zl = prefix[static_cast<std::size_t>(l)];
            const int zr = prefix[static_cast<std::size_t>(r)];
            const int zeros = zr - zl;
            if (k < zeros) {
                l = zl;
                r = zr;
            } else {
                k -= zeros;
                value |= 1LL << level;
                const int base = zero_count_[static_cast<std::size_t>(level)];
                l = base + (l - zl);
                r = base + (r - zr);
            }
        }
        return value;
    }

    int count_less(int left, int right, long long x) const {
        check(left, right);
        if (x <= 0) return 0;
        if (x >> bits_ != 0) return right - left;
        int result = 0;
        int l = left;
        int r = right;
        for (int level = bits_ - 1; level >= 0; --level) {
            const auto& prefix = zeros_before_[static_cast<std::size_t>(level)];
            const int zl = prefix[static_cast<std::size_t>(l)];
            const int zr = prefix[static_cast<std::size_t>(r)];
            if ((x >> level) & 1) {
                result += zr - zl;
                const int base = zero_count_[static_cast<std::size_t>(level)];
                l = base + (l - zl);
                r = base + (r - zr);
            } else {
                l = zl;
                r = zr;
            }
        }
        return result;
    }

    int count_in(int left, int right, long long low, long long high) const {
        if (low >= high) return 0;
        return count_less(left, right, high) - count_less(left, right, low);
    }

    int rank(long long value, int right) const { return count_in(0, right, value, value + 1); }

private:
    void check(int left, int right) const {
        if (left < 0 || right > n_ || left > right) throw std::out_of_range("invalid range");
    }

    int n_;
    int bits_ = 1;
    std::vector<std::vector<int>> zeros_before_;
    std::vector<int> zero_count_;
};

}
