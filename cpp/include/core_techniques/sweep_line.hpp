#pragma once

#include <algorithm>
#include <cstddef>
#include <iterator>
#include <set>
#include <stdexcept>
#include <utility>
#include <vector>

namespace ps::core_techniques {

struct Interval {
    long long start;
    long long end;

    bool operator==(const Interval&) const = default;
};

inline std::vector<std::pair<long long, int>> interval_events(const std::vector<Interval>& intervals) {
    std::vector<std::pair<long long, int>> events;
    events.reserve(2 * intervals.size());
    for (const auto& interval : intervals) {
        if (interval.start > interval.end) throw std::invalid_argument("start after end");
        events.emplace_back(interval.start, +1);
        events.emplace_back(interval.end, -1);
    }
    std::sort(events.begin(), events.end());
    return events;
}

inline std::size_t max_overlap(const std::vector<Interval>& intervals) {
    long long active = 0;
    long long best = 0;
    for (const auto& [time, delta] : interval_events(intervals)) {
        active += delta;
        best = std::max(best, active);
    }
    return static_cast<std::size_t>(best);
}

inline long long covered_length(const std::vector<Interval>& intervals) {
    long long active = 0;
    long long covered = 0;
    long long previous = 0;
    for (const auto& [time, delta] : interval_events(intervals)) {
        if (active > 0) covered += time - previous;
        active += delta;
        previous = time;
    }
    return covered;
}

inline std::vector<Interval> merge_intervals(std::vector<Interval> intervals) {
    std::sort(intervals.begin(), intervals.end(),
              [](const Interval& a, const Interval& b) { return a.start < b.start; });
    std::vector<Interval> merged;
    for (const auto& interval : intervals) {
        if (!merged.empty() && interval.start <= merged.back().end) {
            merged.back().end = std::max(merged.back().end, interval.end);
        } else {
            merged.push_back(interval);
        }
    }
    return merged;
}

struct Building {
    long long left;
    long long right;
    long long height;
};

struct SkylinePoint {
    long long x;
    long long height;

    bool operator==(const SkylinePoint&) const = default;
};

inline std::vector<SkylinePoint> skyline(const std::vector<Building>& buildings) {
    std::vector<std::pair<long long, long long>> events;
    for (const auto& b : buildings) {
        if (b.left >= b.right || b.height <= 0) throw std::invalid_argument("invalid building");
        events.emplace_back(b.left, b.height);
        events.emplace_back(b.right, -b.height);
    }
    std::sort(events.begin(), events.end());
    std::multiset<long long> heights{0};
    std::vector<SkylinePoint> result;
    long long previous = 0;
    std::size_t i = 0;
    while (i < events.size()) {
        const long long x = events[i].first;
        for (; i < events.size() && events[i].first == x; ++i) {
            const long long h = events[i].second;
            if (h > 0) {
                heights.insert(h);
            } else {
                heights.erase(heights.find(-h));
            }
        }
        const long long current = *heights.rbegin();
        if (current != previous) {
            result.push_back({x, current});
            previous = current;
        }
    }
    return result;
}

}
