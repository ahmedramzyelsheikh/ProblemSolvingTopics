#include <doctest/doctest.h>

#include <random>
#include <stdexcept>
#include <vector>

#include "math/matrix.hpp"

using namespace ps::math;

TEST_CASE("matrix power computes Fibonacci and linear recurrences") {
    const long long mod = 1'000'000'007;
    long long a = 0;
    long long b = 1;
    for (int n = 0; n <= 90; ++n) {
        REQUIRE(fibonacci(n, mod) == a % mod);
        const long long next = (a + b) % mod;
        a = b;
        b = next;
    }
    CHECK(fibonacci(1'000'000'000'000'000'000LL, mod) == 209'783'453);
    std::vector<long long> t{0, 1, 1};
    for (int n = 3; n <= 40; ++n) t.push_back(t[static_cast<std::size_t>(n - 1)] + t[static_cast<std::size_t>(n - 2)] + t[static_cast<std::size_t>(n - 3)]);
    for (int n = 0; n <= 40; ++n) REQUIRE(linear_recurrence({1, 1, 1}, {0, 1, 1}, n, mod) == t[static_cast<std::size_t>(n)] % mod);
    std::vector<long long> dice{1};
    for (int n = 1; n <= 30; ++n) {
        long long ways = 0;
        for (int face = 1; face <= 6 && face <= n; ++face) ways += dice[static_cast<std::size_t>(n - face)];
        dice.push_back(ways % mod);
    }
    for (int n = 6; n <= 30; ++n) {
        REQUIRE(linear_recurrence({1, 1, 1, 1, 1, 1}, {dice[0], dice[1], dice[2], dice[3], dice[4], dice[5]}, n, mod) ==
                dice[static_cast<std::size_t>(n)]);
    }
    CHECK_THROWS_AS(linear_recurrence({1}, {1, 2}, 5, mod), std::invalid_argument);
}

TEST_CASE("count walks of a given length") {
    const std::vector<std::vector<int>> cycle{{0, 1, 0, 1}, {1, 0, 1, 0}, {0, 1, 0, 1}, {1, 0, 1, 0}};
    CHECK(count_walks(cycle, 0, 0, 2, 1'000'000'007) == 2);
    CHECK(count_walks(cycle, 0, 1, 2, 1'000'000'007) == 0);
    std::mt19937_64 rng(171);
    for (int iteration = 0; iteration < 50; ++iteration) {
        const std::size_t n = 1 + rng() % 5;
        std::vector<std::vector<int>> adj(n, std::vector<int>(n));
        for (auto& row : adj)
            for (auto& x : row) x = static_cast<int>(rng() % 2);
        const long long length = static_cast<long long>(rng() % 8);
        std::vector<long long> ways(n, 0);
        ways[0] = 1;
        for (long long step = 0; step < length; ++step) {
            std::vector<long long> next(n, 0);
            for (std::size_t u = 0; u < n; ++u)
                for (std::size_t v = 0; v < n; ++v) next[v] += ways[u] * adj[u][v];
            ways = next;
        }
        for (std::size_t v = 0; v < n; ++v) REQUIRE(count_walks(adj, 0, static_cast<int>(v), length, 1'000'000'007) == ways[v]);
    }
}
