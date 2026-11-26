#include <doctest/doctest.h>

#include <random>
#include <set>
#include <vector>

#include "trees/binary_search_tree.hpp"

using namespace ps::trees;

TEST_CASE("binary search tree operations match std::set") {
    BinarySearchTree bst;
    for (long long key : {50, 30, 70, 20, 40, 60, 80}) CHECK(bst.insert(key));
    CHECK_FALSE(bst.insert(40));
    CHECK(bst.height() == 3);
    CHECK(bst.contains(60));
    CHECK(bst.lower_bound(45) == 50);
    CHECK_FALSE(bst.lower_bound(81).has_value());
    CHECK(bst.erase(50));
    CHECK(bst.sorted_keys() == std::vector<long long>{20, 30, 40, 60, 70, 80});
    CHECK_FALSE(bst.erase(50));
    BinarySearchTree chain;
    for (long long key = 1; key <= 1000; ++key) chain.insert(key);
    CHECK(chain.height() == 1000);
    std::mt19937_64 rng(411);
    BinarySearchTree random;
    std::set<long long> reference;
    for (int step = 0; step < 20000; ++step) {
        const long long key = static_cast<long long>(rng() % 500);
        switch (rng() % 4) {
            case 0:
            case 1:
                REQUIRE(random.insert(key) == reference.insert(key).second);
                break;
            case 2:
                REQUIRE(random.erase(key) == (reference.erase(key) == 1));
                break;
            default: {
                REQUIRE(random.contains(key) == (reference.count(key) == 1));
                const auto it = reference.lower_bound(key);
                const auto got = random.lower_bound(key);
                REQUIRE(got.has_value() == (it != reference.end()));
                if (got) REQUIRE(*got == *it);
            }
        }
        REQUIRE(random.size() == reference.size());
    }
    CHECK(random.sorted_keys() == std::vector<long long>(reference.begin(), reference.end()));
}

TEST_CASE("validating a binary search tree") {
    const BinaryTree tree{{1, -1, -1}, {2, -1, -1}, 0};
    CHECK(is_valid_bst(tree, {5, 3, 8}));
    CHECK_FALSE(is_valid_bst(tree, {5, 6, 8}));
    CHECK_FALSE(is_valid_bst(tree, {5, 3, 5}));
    const BinaryTree deep{{1, -1, -1, -1}, {-1, 2, -1, -1}, 0};
    CHECK_FALSE(is_valid_bst(deep, {10, 5, 12, 0}));
}
