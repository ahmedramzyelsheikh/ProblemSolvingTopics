#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <random>
#include <stdexcept>
#include <utility>
#include <vector>

namespace ps::core_techniques {

inline constexpr std::uint64_t kMaxCountingRange = 50000000;

inline void bubble_sort(std::vector<long long>& a) {
    const std::size_t n = a.size();
    for (std::size_t pass = 0; pass + 1 < n; ++pass) {
        bool swapped = false;
        for (std::size_t i = 0; i + 1 < n - pass; ++i) {
            if (a[i] > a[i + 1]) {
                std::swap(a[i], a[i + 1]);
                swapped = true;
            }
        }
        if (!swapped) return;
    }
}

inline void selection_sort(std::vector<long long>& a) {
    const std::size_t n = a.size();
    for (std::size_t i = 0; i + 1 < n; ++i) {
        std::size_t smallest = i;
        for (std::size_t j = i + 1; j < n; ++j) {
            if (a[j] < a[smallest]) smallest = j;
        }
        std::swap(a[i], a[smallest]);
    }
}

inline void insertion_sort(std::vector<long long>& a) {
    for (std::size_t i = 1; i < a.size(); ++i) {
        const long long key = a[i];
        std::size_t j = i;
        while (j > 0 && a[j - 1] > key) {
            a[j] = a[j - 1];
            --j;
        }
        a[j] = key;
    }
}

namespace detail {

inline long long merge_sort(std::vector<long long>& a, std::vector<long long>& buffer, std::size_t lo, std::size_t hi) {
    if (hi - lo <= 1) return 0;
    const std::size_t mid = lo + (hi - lo) / 2;
    long long inversions = merge_sort(a, buffer, lo, mid) + merge_sort(a, buffer, mid, hi);
    std::size_t i = lo;
    std::size_t j = mid;
    std::size_t k = lo;
    while (i < mid && j < hi) {
        if (a[j] < a[i]) {
            inversions += static_cast<long long>(mid - i);
            buffer[k++] = a[j++];
        } else {
            buffer[k++] = a[i++];
        }
    }
    while (i < mid) buffer[k++] = a[i++];
    while (j < hi) buffer[k++] = a[j++];
    std::copy(buffer.begin() + static_cast<std::ptrdiff_t>(lo), buffer.begin() + static_cast<std::ptrdiff_t>(hi),
              a.begin() + static_cast<std::ptrdiff_t>(lo));
    return inversions;
}

inline std::pair<std::size_t, std::size_t> three_way_partition(std::vector<long long>& a, std::size_t lo, std::size_t hi,
                                                               long long pivot) {
    std::size_t lt = lo;
    std::size_t i = lo;
    std::size_t gt = hi;
    while (i < gt) {
        if (a[i] < pivot) {
            std::swap(a[lt++], a[i++]);
        } else if (a[i] > pivot) {
            std::swap(a[i], a[--gt]);
        } else {
            ++i;
        }
    }
    return {lt, gt};
}

inline void sift_down(std::vector<long long>& a, std::size_t root, std::size_t size) {
    while (true) {
        std::size_t largest = root;
        const std::size_t left = 2 * root + 1;
        const std::size_t right = left + 1;
        if (left < size && a[left] > a[largest]) largest = left;
        if (right < size && a[right] > a[largest]) largest = right;
        if (largest == root) return;
        std::swap(a[root], a[largest]);
        root = largest;
    }
}

}

inline long long merge_sort(std::vector<long long>& a) {
    std::vector<long long> buffer(a.size());
    return detail::merge_sort(a, buffer, 0, a.size());
}

inline long long count_inversions(std::vector<long long> a) {
    return merge_sort(a);
}

inline void quick_sort(std::vector<long long>& a, std::uint64_t seed = 0x9E3779B97F4A7C15ULL) {
    std::mt19937_64 rng(seed);
    std::vector<std::pair<std::size_t, std::size_t>> stack{{0, a.size()}};
    while (!stack.empty()) {
        auto [lo, hi] = stack.back();
        stack.pop_back();
        if (hi - lo <= 1) continue;
        const long long pivot = a[lo + rng() % (hi - lo)];
        const auto [lt, gt] = detail::three_way_partition(a, lo, hi, pivot);
        if (lt - lo > hi - gt) {
            stack.emplace_back(lo, lt);
            stack.emplace_back(gt, hi);
        } else {
            stack.emplace_back(gt, hi);
            stack.emplace_back(lo, lt);
        }
    }
}

inline long long quickselect(std::vector<long long>& a, std::size_t k, std::uint64_t seed = 0x9E3779B97F4A7C15ULL) {
    if (k >= a.size()) throw std::out_of_range("k is outside the array");
    std::mt19937_64 rng(seed);
    std::size_t lo = 0;
    std::size_t hi = a.size();
    while (true) {
        const long long pivot = a[lo + rng() % (hi - lo)];
        const auto [lt, gt] = detail::three_way_partition(a, lo, hi, pivot);
        if (k < lt) {
            hi = lt;
        } else if (k >= gt) {
            lo = gt;
        } else {
            return pivot;
        }
    }
}

inline void heap_sort(std::vector<long long>& a) {
    const std::size_t n = a.size();
    for (std::size_t i = n / 2; i-- > 0;) detail::sift_down(a, i, n);
    for (std::size_t end = n; end > 1; --end) {
        std::swap(a[0], a[end - 1]);
        detail::sift_down(a, 0, end - 1);
    }
}

inline void counting_sort(std::vector<long long>& a) {
    if (a.empty()) return;
    const auto [min_it, max_it] = std::minmax_element(a.begin(), a.end());
    const long long low = *min_it;
    const std::uint64_t span = static_cast<std::uint64_t>(*max_it) - static_cast<std::uint64_t>(low);
    if (span >= kMaxCountingRange) throw std::length_error("value range too large for counting sort");
    const std::size_t range = static_cast<std::size_t>(span) + 1;
    std::vector<std::size_t> count(range, 0);
    for (long long x : a) ++count[static_cast<std::size_t>(x - low)];
    std::size_t k = 0;
    for (std::size_t v = 0; v < range; ++v) {
        while (count[v]-- > 0) a[k++] = low + static_cast<long long>(v);
    }
}

inline void radix_sort(std::vector<long long>& a) {
    const std::size_t n = a.size();
    std::vector<std::uint64_t> keys(n);
    std::vector<std::uint64_t> buffer(n);
    for (std::size_t i = 0; i < n; ++i) keys[i] = static_cast<std::uint64_t>(a[i]) ^ (1ULL << 63);
    for (int shift = 0; shift < 64; shift += 8) {
        std::size_t count[257] = {};
        for (std::uint64_t key : keys) ++count[((key >> shift) & 0xFF) + 1];
        for (int d = 0; d < 256; ++d) count[d + 1] += count[d];
        for (std::uint64_t key : keys) buffer[count[(key >> shift) & 0xFF]++] = key;
        keys.swap(buffer);
    }
    for (std::size_t i = 0; i < n; ++i) a[i] = static_cast<long long>(keys[i] ^ (1ULL << 63));
}

}
