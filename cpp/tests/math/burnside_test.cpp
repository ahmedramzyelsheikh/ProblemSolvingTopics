#include <doctest/doctest.h>

#include <algorithm>
#include <set>
#include <vector>

#include "math/burnside.hpp"

using namespace ps::math;

namespace {

long long orbits(int n, int colors, bool reflections) {
    std::set<std::vector<int>> seen;
    long long count = 0;
    std::vector<int> c(static_cast<std::size_t>(n), 0);
    while (true) {
        std::vector<int> best = c;
        for (int shift = 0; shift < n; ++shift) {
            std::vector<int> r(static_cast<std::size_t>(n));
            for (int i = 0; i < n; ++i) r[static_cast<std::size_t>(i)] = c[static_cast<std::size_t>((i + shift) % n)];
            best = std::min(best, r);
            if (reflections) {
                std::reverse(r.begin(), r.end());
                best = std::min(best, r);
            }
        }
        if (seen.insert(best).second) ++count;
        int i = 0;
        while (i < n && c[static_cast<std::size_t>(i)] == colors - 1) c[static_cast<std::size_t>(i++)] = 0;
        if (i == n) break;
        ++c[static_cast<std::size_t>(i)];
    }
    return count;
}

}

TEST_CASE("necklaces and bracelets by Burnside's lemma") {
    const long long mod = 1'000'000'007;
    CHECK(count_necklaces(4, 3, mod) == 24);
    CHECK(count_bracelets(4, 3, mod) == 21);
    CHECK(count_necklaces(6, 2, mod) == 14);
    CHECK(count_bracelets(6, 2, mod) == 13);
    for (int n = 1; n <= 7; ++n) {
        for (int colors = 1; colors <= 4; ++colors) {
            if (colors == 4 && n > 6) continue;
            REQUIRE(count_necklaces(n, colors, mod) == orbits(n, colors, false));
            REQUIRE(count_bracelets(n, colors, mod) == orbits(n, colors, true));
        }
    }
}
