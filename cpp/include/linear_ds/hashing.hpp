#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <stdexcept>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

namespace ps::linear_ds {

inline std::uint64_t splitmix64(std::uint64_t x) {
    x += 0x9E3779B97F4A7C15ULL;
    x = (x ^ (x >> 30)) * 0xBF58476D1CE4E5B9ULL;
    x = (x ^ (x >> 27)) * 0x94D049BB133111EBULL;
    return x ^ (x >> 31);
}

struct SafeHash {
    std::uint64_t seed = 0x2545F4914F6CDD1DULL;

    std::size_t operator()(std::uint64_t x) const { return static_cast<std::size_t>(splitmix64(x + seed)); }
};

class OpenAddressingMap {
public:
    explicit OpenAddressingMap(bool randomized = true, std::uint64_t seed = 0x2545F4914F6CDD1DULL)
        : randomized_(randomized), seed_(seed), slots_(8) {}

    std::size_t size() const { return size_; }
    std::size_t capacity() const { return slots_.size(); }
    std::size_t max_probe_length() const { return max_probe_; }

    void put(long long key, long long value) {
        if (2 * (used_ + 1) > slots_.size()) rehash(size_ + 1 > slots_.size() / 4 ? slots_.size() * 2 : slots_.size());
        std::size_t index = home(key);
        std::optional<std::size_t> first_tombstone;
        for (std::size_t probe = 0;; ++probe, index = (index + 1) & mask()) {
            Slot& slot = slots_[index];
            if (slot.state == State::Empty) {
                Slot& target = first_tombstone ? slots_[*first_tombstone] : slot;
                if (!first_tombstone) ++used_;
                target = {State::Full, key, value};
                ++size_;
                max_probe_ = std::max(max_probe_, probe + 1);
                return;
            }
            if (slot.state == State::Deleted) {
                if (!first_tombstone) first_tombstone = index;
            } else if (slot.key == key) {
                slot.value = value;
                return;
            }
        }
    }

    std::optional<long long> get(long long key) const {
        const auto index = find(key);
        if (!index) return std::nullopt;
        return slots_[*index].value;
    }

    bool contains(long long key) const { return find(key).has_value(); }

    bool erase(long long key) {
        const auto index = find(key);
        if (!index) return false;
        slots_[*index].state = State::Deleted;
        --size_;
        return true;
    }

private:
    enum class State : unsigned char { Empty, Full, Deleted };

    struct Slot {
        State state = State::Empty;
        long long key = 0;
        long long value = 0;
    };

    bool randomized_;
    std::uint64_t seed_;
    std::vector<Slot> slots_;
    std::size_t size_ = 0;
    std::size_t used_ = 0;
    std::size_t max_probe_ = 0;

    std::size_t mask() const { return slots_.size() - 1; }

    std::size_t home(long long key) const {
        const auto raw = static_cast<std::uint64_t>(key);
        return static_cast<std::size_t>((randomized_ ? splitmix64(raw + seed_) : raw) & mask());
    }

    std::optional<std::size_t> find(long long key) const {
        std::size_t index = home(key);
        for (std::size_t probe = 0; probe < slots_.size(); ++probe, index = (index + 1) & mask()) {
            const Slot& slot = slots_[index];
            if (slot.state == State::Empty) return std::nullopt;
            if (slot.state == State::Full && slot.key == key) return index;
        }
        return std::nullopt;
    }

    void rehash(std::size_t new_capacity) {
        std::vector<Slot> old = std::move(slots_);
        slots_.assign(new_capacity, Slot{});
        size_ = 0;
        used_ = 0;
        max_probe_ = 0;
        for (const Slot& slot : old) {
            if (slot.state == State::Full) put(slot.key, slot.value);
        }
    }
};

inline std::optional<std::pair<std::size_t, std::size_t>> two_sum_indices(const std::vector<long long>& a, long long target) {
    std::unordered_map<long long, std::size_t, SafeHash> seen;
    for (std::size_t i = 0; i < a.size(); ++i) {
        const auto it = seen.find(static_cast<long long>(static_cast<std::uint64_t>(target) - static_cast<std::uint64_t>(a[i])));
        if (it != seen.end()) return std::make_pair(it->second, i);
        seen.emplace(a[i], i);
    }
    return std::nullopt;
}

inline std::size_t longest_consecutive_run(const std::vector<long long>& a) {
    const std::unordered_set<long long, SafeHash> values(a.begin(), a.end());
    std::size_t best = 0;
    for (long long x : values) {
        if (values.count(x - 1)) continue;
        std::size_t length = 1;
        while (values.count(x + static_cast<long long>(length))) ++length;
        best = std::max(best, length);
    }
    return best;
}

}
