#pragma once

#include <functional>
#include <utility>

namespace ps::advanced_techniques {

// Guess a hidden number in [1, n]. ask(x) answers −1 if the number is smaller than x, 0 if it is x, 1 if larger.
// Binary search: at most ⌊log₂ n⌋ + 1 questions.
inline long long guess_number(long long n, const std::function<int(long long)>& ask) {
    long long low = 1;
    long long high = n;
    while (true) {
        const long long mid = low + (high - low) / 2;
        const int answer = ask(mid);
        if (answer == 0) return mid;
        if (answer < 0) high = mid - 1;
        else low = mid + 1;
    }
}

// A hidden permutation a[1..n]; value(i) reveals a[i]. Find an index i with a[i] < a[i − 1] and a[i] < a[i + 1]
// (a[0] = a[n + 1] = +∞). Keep an interval whose ends are "downhill-guarded": comparing a[mid] with a[mid + 1] tells
// which half must contain a local minimum. About 2·log₂ n questions.
inline int find_local_minimum(int n, const std::function<int(int)>& value) {
    int low = 1;
    int high = n;
    while (low < high) {
        const int mid = (low + high) / 2;
        if (value(mid) < value(mid + 1)) high = mid;  // a local minimum lies in [low, mid]
        else low = mid + 1;                         // a local minimum lies in [mid + 1, high]
    }
    return low;
}

// Indices of the minimum and the maximum of n hidden values using only comparisons less(i, j) ("a[i] < a[j]"):
// compare in pairs, then the smaller of each pair with the minimum and the larger with the maximum —
// ⌈3n/2⌉ − 2 comparisons instead of 2n − 2.
inline std::pair<int, int> min_and_max(int n, const std::function<bool(int, int)>& less) {
    if (n == 1) return {0, 0};
    int lowest;
    int highest;
    int start;
    if (n % 2 == 0) {
        if (less(0, 1)) {
            lowest = 0;
            highest = 1;
        } else {
            lowest = 1;
            highest = 0;
        }
        start = 2;
    } else {
        lowest = highest = 0;
        start = 1;
    }
    for (int i = start; i + 1 < n; i += 2) {
        int small = i;
        int large = i + 1;
        if (less(large, small)) std::swap(small, large);
        if (less(small, lowest)) lowest = small;
        if (less(highest, large)) highest = large;
    }
    return {lowest, highest};
}

}
