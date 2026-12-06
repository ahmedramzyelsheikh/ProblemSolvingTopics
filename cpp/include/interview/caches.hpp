#pragma once

#include <cstddef>
#include <list>
#include <optional>
#include <unordered_map>
#include <utility>

namespace ps::interview {

// Least-recently-used cache: get and put in O(1) on average.
// A list keeps the entries from the most to the least recently used one; a hash map points from each key to its node,
// so an entry is found, moved to the front (splice) or evicted from the back in O(1).
template <class Key, class Value>
class LruCache {
public:
    explicit LruCache(std::size_t capacity) : capacity_(capacity) {}

    // The value for key (marking it as most recently used), or nullopt.
    std::optional<Value> get(const Key& key) {
        auto it = index_.find(key);
        if (it == index_.end()) return std::nullopt;
        order_.splice(order_.begin(), order_, it->second);
        return it->second->second;
    }

    // Inserts or updates key; when a new key does not fit, the least recently used entry is evicted first.
    void put(const Key& key, const Value& value) {
        if (capacity_ == 0) return;
        auto it = index_.find(key);
        if (it != index_.end()) {
            it->second->second = value;
            order_.splice(order_.begin(), order_, it->second);
            return;
        }
        if (order_.size() == capacity_) {
            index_.erase(order_.back().first);
            order_.pop_back();
        }
        order_.emplace_front(key, value);
        index_.emplace(key, order_.begin());
    }

    std::size_t size() const { return order_.size(); }

private:
    using Order = std::list<std::pair<Key, Value>>;

    std::size_t capacity_;
    Order order_;
    std::unordered_map<Key, typename Order::iterator> index_;
};

// Least-frequently-used cache, ties broken by least recent use: get and put in O(1) on average.
// Every frequency has a bucket — a list of its keys from the most to the least recently used — and the smallest
// non-empty frequency is tracked. A use moves the key from bucket f to the front of bucket f + 1; if bucket f becomes
// empty and f was the minimum, the minimum becomes f + 1. A new key always has frequency 1, so the minimum resets to 1.
template <class Key, class Value>
class LfuCache {
public:
    explicit LfuCache(std::size_t capacity) : capacity_(capacity) {}

    std::optional<Value> get(const Key& key) {
        auto it = entries_.find(key);
        if (it == entries_.end()) return std::nullopt;
        touch(key, it->second);
        return it->second.value;
    }

    // Inserts or updates key (an update counts as a use); when a new key does not fit, the least frequently used
    // entry — the least recently used among those — is evicted first.
    void put(const Key& key, const Value& value) {
        if (capacity_ == 0) return;
        auto it = entries_.find(key);
        if (it != entries_.end()) {
            it->second.value = value;
            touch(key, it->second);
            return;
        }
        if (entries_.size() == capacity_) {
            auto bucket = buckets_.find(min_frequency_);
            entries_.erase(bucket->second.back());
            bucket->second.pop_back();
            if (bucket->second.empty()) buckets_.erase(bucket);
        }
        auto& first = buckets_[1];
        first.push_front(key);
        entries_.emplace(key, Entry{value, 1, first.begin()});
        min_frequency_ = 1;
    }

    std::size_t size() const { return entries_.size(); }

    // The use count of key (0 if absent); for tests and explanations.
    long long frequency(const Key& key) const {
        auto it = entries_.find(key);
        return it == entries_.end() ? 0 : it->second.frequency;
    }

private:
    using Bucket = std::list<Key>;

    struct Entry {
        Value value;
        long long frequency;
        typename Bucket::iterator position;
    };

    void touch(const Key& key, Entry& entry) {
        auto bucket = buckets_.find(entry.frequency);
        bucket->second.erase(entry.position);
        if (bucket->second.empty()) {
            buckets_.erase(bucket);
            if (min_frequency_ == entry.frequency) ++min_frequency_;
        }
        ++entry.frequency;
        auto& next = buckets_[entry.frequency];
        next.push_front(key);
        entry.position = next.begin();
    }

    std::size_t capacity_;
    std::unordered_map<Key, Entry> entries_;
    std::unordered_map<long long, Bucket> buckets_;
    long long min_frequency_ = 0;
};

}  // namespace ps::interview
