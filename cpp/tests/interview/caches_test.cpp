#include <doctest/doctest.h>

#include <cstddef>
#include <optional>
#include <random>
#include <vector>

#include "interview/caches.hpp"

using namespace ps::interview;

namespace {

// Brute-force cache: a plain array of entries with use counts and last-use times; eviction scans all of them.
struct BruteCache {
    struct Entry {
        int key;
        int value;
        long long frequency;
        long long last_use;
    };

    std::size_t capacity;
    bool lfu;
    std::vector<Entry> entries;
    long long clock = 0;

    int find(int key) const {
        for (int i = 0; i < static_cast<int>(entries.size()); ++i) {
            if (entries[i].key == key) return i;
        }
        return -1;
    }

    std::optional<int> get(int key) {
        const int i = find(key);
        if (i < 0) return std::nullopt;
        ++entries[i].frequency;
        entries[i].last_use = ++clock;
        return entries[i].value;
    }

    void put(int key, int value) {
        if (capacity == 0) return;
        const int i = find(key);
        if (i >= 0) {
            entries[i].value = value;
            ++entries[i].frequency;
            entries[i].last_use = ++clock;
            return;
        }
        if (entries.size() == capacity) {
            int victim = 0;
            for (int j = 1; j < static_cast<int>(entries.size()); ++j) {
                const auto& a = entries[j];
                const auto& b = entries[victim];
                const bool earlier = lfu ? (a.frequency < b.frequency ||
                                            (a.frequency == b.frequency && a.last_use < b.last_use))
                                         : a.last_use < b.last_use;
                if (earlier) victim = j;
            }
            entries.erase(entries.begin() + victim);
        }
        entries.push_back({key, value, 1, ++clock});
    }
};

template <class Cache>
void compare_with_brute(bool lfu, unsigned seed) {
    std::mt19937 rng(seed);
    for (int round = 0; round < 200; ++round) {
        const std::size_t capacity = rng() % 6;
        Cache cache(capacity);
        BruteCache brute{capacity, lfu, {}};
        const int keys = 1 + static_cast<int>(rng() % 10);
        for (int step = 0; step < 300; ++step) {
            const int key = static_cast<int>(rng() % static_cast<unsigned>(keys));
            if (rng() % 2 == 0) {
                REQUIRE(cache.get(key) == brute.get(key));
            } else {
                const int value = static_cast<int>(rng() % 1000);
                cache.put(key, value);
                brute.put(key, value);
            }
            REQUIRE(cache.size() == brute.entries.size());
        }
    }
}

}  // namespace

TEST_CASE("LRU cache: LeetCode 146 example") {
    LruCache<int, int> cache(2);
    cache.put(1, 1);
    cache.put(2, 2);
    CHECK(cache.get(1) == 1);
    cache.put(3, 3);  // evicts 2
    CHECK(cache.get(2) == std::nullopt);
    cache.put(4, 4);  // evicts 1
    CHECK(cache.get(1) == std::nullopt);
    CHECK(cache.get(3) == 3);
    CHECK(cache.get(4) == 4);
}

TEST_CASE("LRU cache: updating a key refreshes it, capacity 0 stores nothing") {
    LruCache<int, int> cache(2);
    cache.put(1, 1);
    cache.put(2, 2);
    cache.put(1, 10);  // 1 is now the most recent
    cache.put(3, 3);   // evicts 2
    CHECK(cache.get(1) == 10);
    CHECK(cache.get(2) == std::nullopt);
    CHECK(cache.size() == 2);

    LruCache<int, int> empty(0);
    empty.put(1, 1);
    CHECK(empty.get(1) == std::nullopt);
    CHECK(empty.size() == 0);
}

TEST_CASE("LFU cache: LeetCode 460 example") {
    LfuCache<int, int> cache(2);
    cache.put(1, 1);
    cache.put(2, 2);
    CHECK(cache.get(1) == 1);
    cache.put(3, 3);  // 2 has the lowest frequency
    CHECK(cache.get(2) == std::nullopt);
    CHECK(cache.get(3) == 3);
    cache.put(4, 4);  // 1 and 3 both have frequency 2; 1 is less recent
    CHECK(cache.get(1) == std::nullopt);
    CHECK(cache.get(3) == 3);
    CHECK(cache.get(4) == 4);
    CHECK(cache.frequency(3) == 3);
    CHECK(cache.frequency(4) == 2);
}

TEST_CASE("LRU cache matches a brute-force simulation") {
    for (unsigned seed = 1; seed <= 5; ++seed) compare_with_brute<LruCache<int, int>>(false, seed);
}

TEST_CASE("LFU cache matches a brute-force simulation") {
    for (unsigned seed = 1; seed <= 5; ++seed) compare_with_brute<LfuCache<int, int>>(true, seed);
}
