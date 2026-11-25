#include <doctest/doctest.h>

#include <algorithm>
#include <functional>
#include <string>
#include <vector>

#include "math/catalan_stirling.hpp"

using namespace ps::math;

TEST_CASE("Catalan numbers count balanced bracket sequences") {
    const long long mod = 1'000'000'007;
    const auto catalan = catalan_numbers(30, mod);
    const long long known[] = {1, 1, 2, 5, 14, 42, 132, 429, 1430, 4862, 16796};
    for (int i = 0; i <= 10; ++i) REQUIRE(catalan[static_cast<std::size_t>(i)] == known[i]);
    for (int n = 0; n <= 10; ++n) {
        long long count = 0;
        for (int mask = 0; mask < (1 << (2 * n)); ++mask) {
            int depth = 0;
            bool ok = true;
            for (int i = 0; i < 2 * n && ok; ++i) {
                depth += (mask >> i & 1) ? 1 : -1;
                ok = depth >= 0;
            }
            count += ok && depth == 0 ? 1 : 0;
        }
        REQUIRE(catalan[static_cast<std::size_t>(n)] == count);
    }
    for (std::size_t n = 1; n < catalan.size(); ++n) {
        long long sum = 0;
        for (std::size_t i = 0; i < n; ++i) sum = (sum + catalan[i] * catalan[n - 1 - i]) % mod;
        REQUIRE(catalan[n] == sum);
    }
}

TEST_CASE("Stirling numbers and Bell numbers") {
    const long long mod = 1'000'000'007;
    const auto s2 = stirling_second_kind(12, mod);
    const auto s1 = stirling_first_kind(12, mod);
    const auto bell = bell_numbers(12, mod);
    CHECK(s2[4][2] == 7);
    CHECK(s1[4][2] == 11);
    CHECK(bell[5] == 52);
    for (int n = 1; n <= 8; ++n) {
        std::vector<long long> partitions(static_cast<std::size_t>(n) + 1, 0);
        std::vector<int> block(static_cast<std::size_t>(n), 0);
        std::function<void(int, int)> assign = [&](int i, int used) {
            if (i == n) {
                ++partitions[static_cast<std::size_t>(used)];
                return;
            }
            for (int b = 0; b <= used && b < n; ++b) assign(i + 1, b == used ? used + 1 : used);
        };
        assign(0, 0);
        long long total = 0;
        for (int k = 0; k <= n; ++k) {
            REQUIRE(s2[static_cast<std::size_t>(n)][static_cast<std::size_t>(k)] == partitions[static_cast<std::size_t>(k)]);
            total += partitions[static_cast<std::size_t>(k)];
        }
        REQUIRE(bell[static_cast<std::size_t>(n)] == total);
        std::vector<int> p(static_cast<std::size_t>(n));
        for (int i = 0; i < n; ++i) p[static_cast<std::size_t>(i)] = i;
        std::vector<long long> by_cycles(static_cast<std::size_t>(n) + 1, 0);
        do {
            std::vector<bool> seen(static_cast<std::size_t>(n), false);
            int cycles = 0;
            for (int i = 0; i < n; ++i) {
                if (seen[static_cast<std::size_t>(i)]) continue;
                ++cycles;
                for (int j = i; !seen[static_cast<std::size_t>(j)]; j = p[static_cast<std::size_t>(j)]) seen[static_cast<std::size_t>(j)] = true;
            }
            ++by_cycles[static_cast<std::size_t>(cycles)];
        } while (std::next_permutation(p.begin(), p.end()));
        for (int k = 0; k <= n; ++k) REQUIRE(s1[static_cast<std::size_t>(n)][static_cast<std::size_t>(k)] == by_cycles[static_cast<std::size_t>(k)]);
    }
}
