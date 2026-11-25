#include <doctest/doctest.h>

#include <cmath>
#include <cstdint>
#include <random>
#include <set>
#include <stdexcept>
#include <vector>

#include "math/gaussian_elimination.hpp"

using namespace ps::math;

TEST_CASE("linear systems modulo a prime") {
    const long long p = 7;
    auto unique = solve_mod_system({{1, 1}, {1, 6}}, {3, 1}, p);
    CHECK(unique.kind == SolutionKind::Unique);
    CHECK(unique.solution == std::vector<long long>{2, 1});
    CHECK(solve_mod_system({{1, 1}, {2, 2}}, {1, 3}, p).kind == SolutionKind::None);
    const auto infinite = solve_mod_system({{1, 1}, {2, 2}}, {1, 2}, p);
    CHECK(infinite.kind == SolutionKind::Infinite);
    CHECK(infinite.rank == 1);
    std::mt19937_64 rng(181);
    for (int iteration = 0; iteration < 300; ++iteration) {
        const std::size_t rows = 1 + rng() % 3;
        const std::size_t cols = 1 + rng() % 3;
        std::vector<std::vector<long long>> a(rows, std::vector<long long>(cols));
        std::vector<long long> b(rows);
        for (auto& row : a)
            for (auto& x : row) x = static_cast<long long>(rng() % 5);
        for (auto& x : b) x = static_cast<long long>(rng() % 5);
        long long solutions = 0;
        std::size_t total = 1;
        for (std::size_t c = 0; c < cols; ++c) total *= 5;
        for (std::size_t code = 0; code < total; ++code) {
            std::vector<long long> x(cols);
            std::size_t rest = code;
            for (auto& v : x) {
                v = static_cast<long long>(rest % 5);
                rest /= 5;
            }
            bool ok = true;
            for (std::size_t r = 0; r < rows && ok; ++r) {
                long long sum = 0;
                for (std::size_t c = 0; c < cols; ++c) sum += a[r][c] * x[c];
                ok = sum % 5 == b[r];
            }
            solutions += ok ? 1 : 0;
        }
        const auto result = solve_mod_system(a, b, 5);
        const SolutionKind expected = solutions == 0 ? SolutionKind::None : solutions == 1 ? SolutionKind::Unique : SolutionKind::Infinite;
        REQUIRE(result.kind == expected);
        if (solutions > 0) {
            long long power = 1;
            for (std::size_t c = result.rank; c < cols; ++c) power *= 5;
            REQUIRE(power == solutions);
            for (std::size_t r = 0; r < rows; ++r) {
                long long sum = 0;
                for (std::size_t c = 0; c < cols; ++c) sum += a[r][c] * result.solution[c];
                REQUIRE(sum % 5 == b[r]);
            }
        }
    }
}

TEST_CASE("real linear systems with partial pivoting") {
    const auto x = solve_real_system({{2, 1, -1}, {-3, -1, 2}, {-2, 1, 2}}, {8, -11, -3});
    CHECK(x[0] == doctest::Approx(2));
    CHECK(x[1] == doctest::Approx(3));
    CHECK(x[2] == doctest::Approx(-1));
    CHECK_THROWS_AS(solve_real_system({{1, 2}, {2, 4}}, {1, 2}), std::domain_error);
}

TEST_CASE("XOR basis") {
    XorBasis basis;
    CHECK(basis.insert(5));
    CHECK(basis.insert(3));
    CHECK_FALSE(basis.insert(6));
    CHECK(basis.size() == 2);
    CHECK(basis.max_xor() == 6);
    CHECK(basis.contains(0));
    CHECK(basis.contains(6));
    CHECK_FALSE(basis.contains(1));
    std::mt19937_64 rng(182);
    for (int iteration = 0; iteration < 200; ++iteration) {
        std::vector<std::uint64_t> values(rng() % 10);
        for (auto& v : values) v = rng() % 64;
        XorBasis b;
        for (auto v : values) b.insert(v);
        std::set<std::uint64_t> reachable;
        for (std::size_t mask = 0; mask < (std::size_t{1} << values.size()); ++mask) {
            std::uint64_t x = 0;
            for (std::size_t i = 0; i < values.size(); ++i)
                if (mask >> i & 1) x ^= values[i];
            reachable.insert(x);
        }
        REQUIRE(reachable.size() == (std::size_t{1} << b.size()));
        REQUIRE(b.max_xor() == *reachable.rbegin());
        for (std::uint64_t x = 0; x < 64; ++x) REQUIRE(b.contains(x) == (reachable.count(x) == 1));
    }
}
