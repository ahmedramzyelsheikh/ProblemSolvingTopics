#pragma once

#include <algorithm>
#include <cstddef>
#include <stdexcept>
#include <utility>
#include <vector>

namespace ps::core_techniques {

class CoordinateCompressor {
public:
    explicit CoordinateCompressor(std::vector<long long> values) : values_(std::move(values)) {
        std::sort(values_.begin(), values_.end());
        values_.erase(std::unique(values_.begin(), values_.end()), values_.end());
    }

    std::size_t size() const { return values_.size(); }

    std::size_t index_of(long long x) const {
        const auto it = std::lower_bound(values_.begin(), values_.end(), x);
        if (it == values_.end() || *it != x) throw std::out_of_range("value was not compressed");
        return static_cast<std::size_t>(it - values_.begin());
    }

    std::size_t count_less(long long x) const {
        return static_cast<std::size_t>(std::lower_bound(values_.begin(), values_.end(), x) - values_.begin());
    }

    long long value_at(std::size_t index) const { return values_.at(index); }

private:
    std::vector<long long> values_;
};

inline std::vector<std::size_t> compress(const std::vector<long long>& a) {
    const CoordinateCompressor compressor(a);
    std::vector<std::size_t> ranks(a.size());
    for (std::size_t i = 0; i < a.size(); ++i) ranks[i] = compressor.index_of(a[i]);
    return ranks;
}

struct Rectangle {
    long long x1;
    long long y1;
    long long x2;
    long long y2;
};

inline long long union_area(const std::vector<Rectangle>& rectangles) {
    std::vector<long long> xs;
    std::vector<long long> ys;
    for (const auto& r : rectangles) {
        if (r.x1 >= r.x2 || r.y1 >= r.y2) throw std::invalid_argument("empty rectangle");
        xs.insert(xs.end(), {r.x1, r.x2});
        ys.insert(ys.end(), {r.y1, r.y2});
    }
    const CoordinateCompressor cx(xs);
    const CoordinateCompressor cy(ys);
    const std::size_t width = cx.size();
    const std::size_t height = cy.size();
    if (width == 0) return 0;
    std::vector<std::vector<int>> cover(width + 1, std::vector<int>(height + 1, 0));
    for (const auto& r : rectangles) {
        const std::size_t a = cx.index_of(r.x1);
        const std::size_t b = cx.index_of(r.x2);
        const std::size_t c = cy.index_of(r.y1);
        const std::size_t d = cy.index_of(r.y2);
        ++cover[a][c];
        --cover[a][d];
        --cover[b][c];
        ++cover[b][d];
    }
    long long area = 0;
    for (std::size_t i = 0; i + 1 < width; ++i) {
        for (std::size_t j = 0; j + 1 < height; ++j) {
            if (i > 0) cover[i][j] += cover[i - 1][j];
            if (j > 0) cover[i][j] += cover[i][j - 1];
            if (i > 0 && j > 0) cover[i][j] -= cover[i - 1][j - 1];
            if (cover[i][j] > 0) {
                area += (cx.value_at(i + 1) - cx.value_at(i)) * (cy.value_at(j + 1) - cy.value_at(j));
            }
        }
    }
    return area;
}

}
