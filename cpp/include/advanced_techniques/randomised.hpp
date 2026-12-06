#pragma once

#include <cstdint>
#include <random>
#include <unordered_map>
#include <utility>
#include <vector>

namespace ps::advanced_techniques {

// k-th smallest element (0-based) by randomised quickselect: expected O(n), whatever the input order.
inline long long quickselect(std::vector<long long> a, std::size_t k, std::mt19937_64& rng) {
    std::size_t low = 0;
    std::size_t high = a.size();  // search in [low, high)
    while (true) {
        const long long pivot = a[low + rng() % (high - low)];
        // Three-way partition: < pivot | == pivot | > pivot.
        std::size_t lt = low;
        std::size_t i = low;
        std::size_t gt = high;
        while (i < gt) {
            if (a[i] < pivot) std::swap(a[lt++], a[i++]);
            else if (a[i] > pivot) std::swap(a[i], a[--gt]);
            else ++i;
        }
        if (k < lt) high = lt;
        else if (k >= gt) low = gt;
        else return pivot;
    }
}

// Freivalds: is A · B = C (n × n, entries mod p)? Each round multiplies by a random 0/1 vector in O(n²); a wrong C
// survives a round with probability ≤ 1/2, so after `rounds` rounds the error probability is ≤ 2^−rounds.
inline bool freivalds(const std::vector<std::vector<long long>>& a, const std::vector<std::vector<long long>>& b,
                      const std::vector<std::vector<long long>>& c, int rounds, std::mt19937_64& rng, long long p = 1'000'000'007) {
    const std::size_t n = a.size();
    const auto multiply = [&](const std::vector<std::vector<long long>>& m, const std::vector<long long>& v) {
        std::vector<long long> out(n, 0);
        for (std::size_t i = 0; i < n; ++i) {
            for (std::size_t j = 0; j < n; ++j) out[i] = (out[i] + m[i][j] % p * v[j]) % p;
        }
        return out;
    };
    for (int round = 0; round < rounds; ++round) {
        std::vector<long long> x(n);
        for (auto& value : x) value = static_cast<long long>(rng() & 1ULL);
        if (multiply(a, multiply(b, x)) != multiply(c, x)) return false;
    }
    return true;
}

// Random multiset hashing: every value gets a random 64-bit key; the hash of a range is the (wrapping) sum of its keys,
// so two ranges with equal hashes hold the same multiset with overwhelming probability.
class RangeMultisetHash {
public:
    RangeMultisetHash(const std::vector<int>& a, std::mt19937_64& rng) : prefix_(a.size() + 1, 0) {
        for (std::size_t i = 0; i < a.size(); ++i) prefix_[i + 1] = prefix_[i] + key(a[i], rng);
        // Hashes of the permutations {1, …, k}.
        permutation_.assign(a.size() + 1, 0);
        for (std::size_t k = 1; k <= a.size(); ++k) permutation_[k] = permutation_[k - 1] + key(static_cast<int>(k), rng);
    }

    // Hash of a[l, r).
    std::uint64_t range(std::size_t l, std::size_t r) const { return prefix_[r] - prefix_[l]; }

    bool same_multiset(std::size_t l1, std::size_t r1, std::size_t l2, std::size_t r2) const {
        return r1 - l1 == r2 - l2 && range(l1, r1) == range(l2, r2);
    }

    // Does a[l, r) contain each of 1 … (r − l) exactly once?
    bool is_permutation(std::size_t l, std::size_t r) const { return range(l, r) == permutation_[r - l]; }

private:
    std::uint64_t key(int value, std::mt19937_64& rng) {
        const auto it = keys_.find(value);
        if (it != keys_.end()) return it->second;
        return keys_[value] = rng();
    }

    std::unordered_map<int, std::uint64_t> keys_;
    std::vector<std::uint64_t> prefix_;
    std::vector<std::uint64_t> permutation_;
};

// Fisher–Yates: every permutation equally likely.
template <class T>
void shuffle_uniform(std::vector<T>& a, std::mt19937_64& rng) {
    for (std::size_t i = a.size(); i > 1; --i) std::swap(a[i - 1], a[rng() % i]);
}

// Reservoir sampling: k items chosen uniformly from a stream of unknown length, O(k) memory.
template <class T>
std::vector<T> reservoir_sample(const std::vector<T>& stream, std::size_t k, std::mt19937_64& rng) {
    std::vector<T> sample;
    for (std::size_t i = 0; i < stream.size(); ++i) {
        if (sample.size() < k) {
            sample.push_back(stream[i]);
        } else {
            const std::size_t j = rng() % (i + 1);
            if (j < k) sample[j] = stream[i];
        }
    }
    return sample;
}

}
