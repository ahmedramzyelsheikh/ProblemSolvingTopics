#include <doctest/doctest.h>

#include <random>
#include <string>

#include "strings/minimum_rotation.hpp"

using namespace ps::strings;

namespace {

std::string random_string(std::mt19937_64& rng, std::size_t length, int alphabet) {
    std::string s(length, 'a');
    for (auto& c : s) c = static_cast<char>('a' + rng() % static_cast<unsigned>(alphabet));
    return s;
}

}

TEST_CASE("minimum rotation of examples") {
    CHECK(minimum_rotation("bbaaccaadd") == 2);
    CHECK(canonical_rotation("bbaaccaadd") == "aaccaaddbb");
    CHECK(minimum_rotation("abab") == 0);
    CHECK(minimum_rotation("baba") == 1);
    CHECK(minimum_rotation("") == 0);
    CHECK(are_rotations("abcde", "cdeab"));
    CHECK_FALSE(are_rotations("abcde", "abced"));
}

TEST_CASE("minimum rotation matches trying every rotation") {
    std::mt19937_64 rng(9101);
    for (int iteration = 0; iteration < 500; ++iteration) {
        const std::string s = random_string(rng, 1 + rng() % 30, 1 + static_cast<int>(rng() % 3));
        int best = 0;
        std::string best_rotation = s;
        for (std::size_t r = 1; r < s.size(); ++r) {
            const std::string rotation = s.substr(r) + s.substr(0, r);
            if (rotation < best_rotation) {
                best_rotation = rotation;
                best = static_cast<int>(r);
            }
        }
        REQUIRE(minimum_rotation(s) == best);
        REQUIRE(canonical_rotation(s) == best_rotation);
        const std::size_t r = rng() % s.size();
        REQUIRE(are_rotations(s, s.substr(r) + s.substr(0, r)));
    }
}
