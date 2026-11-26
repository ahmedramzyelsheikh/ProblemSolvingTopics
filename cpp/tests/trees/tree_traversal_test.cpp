#include <doctest/doctest.h>

#include <algorithm>
#include <functional>
#include <numeric>
#include <random>
#include <stdexcept>
#include <vector>

#include "tree_test_support.hpp"
#include "trees/tree_traversal.hpp"

using namespace ps::trees;

TEST_CASE("rooting a tree gives parents, depths and subtree sizes") {
    const auto adjacency = adjacency_from_edges(6, {{0, 1}, {0, 2}, {1, 3}, {1, 4}, {2, 5}});
    const auto tree = root_tree(adjacency, 0);
    CHECK(tree.parent == std::vector<int>{-1, 0, 0, 1, 1, 2});
    CHECK(tree.depth == std::vector<int>{0, 1, 1, 2, 2, 2});
    CHECK(tree.subtree_size == std::vector<int>{6, 3, 2, 1, 1, 1});
    CHECK(tree.preorder == std::vector<int>{0, 1, 3, 4, 2, 5});
    CHECK(level_order(adjacency, 0) == std::vector<std::vector<int>>{{0}, {1, 2}, {3, 4, 5}});
    CHECK_THROWS_AS(root_tree(adjacency_from_edges(3, {{0, 1}}), 0), std::invalid_argument);
    CHECK_THROWS_AS(root_tree(adjacency_from_edges(3, {{0, 1}, {1, 2}, {2, 0}}), 0), std::invalid_argument);
    std::mt19937_64 rng(401);
    for (int iteration = 0; iteration < 100; ++iteration) {
        const int n = 1 + static_cast<int>(rng() % 40);
        const auto adj = adjacency_from_edges(n, testing::random_tree_edges(n, rng));
        const int root = static_cast<int>(rng() % static_cast<unsigned>(n));
        const auto rooted = root_tree(adj, root);
        const auto distance = testing::all_pairs_distances(adj);
        for (int v = 0; v < n; ++v) {
            REQUIRE(rooted.depth[static_cast<std::size_t>(v)] == distance[static_cast<std::size_t>(root)][static_cast<std::size_t>(v)]);
            int size = 0;
            for (int u = 0; u < n; ++u) {
                const bool below = distance[static_cast<std::size_t>(root)][static_cast<std::size_t>(u)] ==
                                   distance[static_cast<std::size_t>(root)][static_cast<std::size_t>(v)] + distance[static_cast<std::size_t>(v)][static_cast<std::size_t>(u)];
                size += below ? 1 : 0;
            }
            REQUIRE(rooted.subtree_size[static_cast<std::size_t>(v)] == size);
        }
        const auto levels = level_order(adj, root);
        for (std::size_t level = 0; level < levels.size(); ++level)
            for (int v : levels[level]) REQUIRE(distance[static_cast<std::size_t>(root)][static_cast<std::size_t>(v)] == static_cast<int>(level));
    }
}

TEST_CASE("binary tree traversals and reconstruction") {
    BinaryTree tree{{1, 3, -1, -1, -1}, {2, 4, -1, -1, -1}, 0};
    CHECK(preorder(tree) == std::vector<int>{0, 1, 3, 4, 2});
    CHECK(inorder(tree) == std::vector<int>{3, 1, 4, 0, 2});
    CHECK(postorder(tree) == std::vector<int>{3, 4, 1, 2, 0});
    std::mt19937_64 rng(402);
    for (int iteration = 0; iteration < 200; ++iteration) {
        const int n = static_cast<int>(rng() % 30);
        BinaryTree random{std::vector<int>(static_cast<std::size_t>(n), -1), std::vector<int>(static_cast<std::size_t>(n), -1), n == 0 ? -1 : 0};
        std::vector<int> label(static_cast<std::size_t>(n));
        std::iota(label.begin(), label.end(), 0);
        std::shuffle(label.begin(), label.end(), rng);
        if (n > 0) random.root = label[0];
        for (int i = 1; i < n; ++i) {
            int u = label[0];
            while (true) {
                auto& slot = rng() % 2 ? random.left[static_cast<std::size_t>(u)] : random.right[static_cast<std::size_t>(u)];
                if (slot < 0) {
                    slot = label[static_cast<std::size_t>(i)];
                    break;
                }
                u = slot;
            }
        }
        std::vector<int> pre;
        std::vector<int> in;
        std::vector<int> post;
        std::function<void(int)> walk = [&](int u) {
            if (u < 0) return;
            pre.push_back(u);
            walk(random.left[static_cast<std::size_t>(u)]);
            in.push_back(u);
            walk(random.right[static_cast<std::size_t>(u)]);
            post.push_back(u);
        };
        walk(random.root);
        REQUIRE(preorder(random) == pre);
        REQUIRE(inorder(random) == in);
        REQUIRE(postorder(random) == post);
        const auto rebuilt = build_from_preorder_inorder(pre, in);
        REQUIRE(rebuilt.root == random.root);
        REQUIRE(rebuilt.left == random.left);
        REQUIRE(rebuilt.right == random.right);
    }
}
