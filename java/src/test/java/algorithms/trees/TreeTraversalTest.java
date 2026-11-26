package algorithms.trees;

import static org.junit.jupiter.api.Assertions.assertArrayEquals;
import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertThrows;

import algorithms.trees.TreeTraversal.BinaryTree;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.Collections;
import java.util.List;
import java.util.Random;
import org.junit.jupiter.api.Test;

class TreeTraversalTest {

    @Test
    void rootingMatchesDistances() {
        var adjacency = TreeTraversal.adjacencyFromEdges(6, new int[][] {{0, 1}, {0, 2}, {1, 3}, {1, 4}, {2, 5}});
        var tree = TreeTraversal.rootTree(adjacency, 0);
        assertArrayEquals(new int[] {-1, 0, 0, 1, 1, 2}, tree.parent());
        assertArrayEquals(new int[] {0, 1, 1, 2, 2, 2}, tree.depth());
        assertArrayEquals(new int[] {6, 3, 2, 1, 1, 1}, tree.subtreeSize());
        assertArrayEquals(new int[] {0, 1, 3, 4, 2, 5}, tree.preorder());
        assertEquals(List.of(List.of(0), List.of(1, 2), List.of(3, 4, 5)), TreeTraversal.levelOrder(adjacency, 0));
        assertThrows(IllegalArgumentException.class, () -> TreeTraversal.rootTree(TreeTraversal.adjacencyFromEdges(3, new int[][] {{0, 1}}), 0));
        assertThrows(IllegalArgumentException.class,
                () -> TreeTraversal.rootTree(TreeTraversal.adjacencyFromEdges(3, new int[][] {{0, 1}, {1, 2}, {2, 0}}), 0));
        Random random = new Random(401);
        for (int iteration = 0; iteration < 100; iteration++) {
            int n = 1 + random.nextInt(40);
            var adj = TreeTraversal.adjacencyFromEdges(n, TreeTestSupport.randomTreeEdges(n, random));
            int root = random.nextInt(n);
            var rooted = TreeTraversal.rootTree(adj, root);
            int[][] d = TreeTestSupport.allPairsDistances(adj);
            for (int v = 0; v < n; v++) {
                assertEquals(d[root][v], rooted.depth()[v]);
                int size = 0;
                for (int u = 0; u < n; u++) if (d[root][u] == d[root][v] + d[v][u]) size++;
                assertEquals(size, rooted.subtreeSize()[v]);
            }
            var levels = TreeTraversal.levelOrder(adj, root);
            for (int level = 0; level < levels.size(); level++)
                for (int v : levels.get(level)) assertEquals(level, d[root][v]);
        }
    }

    @Test
    void binaryTraversalsAndReconstruction() {
        var tree = new BinaryTree(new int[] {1, 3, -1, -1, -1}, new int[] {2, 4, -1, -1, -1}, 0);
        assertEquals(List.of(0, 1, 3, 4, 2), TreeTraversal.preorder(tree));
        assertEquals(List.of(3, 1, 4, 0, 2), TreeTraversal.inorder(tree));
        assertEquals(List.of(3, 4, 1, 2, 0), TreeTraversal.postorder(tree));
        Random random = new Random(402);
        for (int iteration = 0; iteration < 200; iteration++) {
            int n = random.nextInt(30);
            int[] left = new int[n];
            int[] right = new int[n];
            Arrays.fill(left, -1);
            Arrays.fill(right, -1);
            List<Integer> label = new ArrayList<>();
            for (int i = 0; i < n; i++) label.add(i);
            Collections.shuffle(label, random);
            for (int i = 1; i < n; i++) {
                int u = label.get(0);
                while (true) {
                    int[] side = random.nextBoolean() ? left : right;
                    if (side[u] < 0) {
                        side[u] = label.get(i);
                        break;
                    }
                    u = side[u];
                }
            }
            var randomTree = new BinaryTree(left, right, n == 0 ? -1 : label.get(0));
            List<Integer> pre = new ArrayList<>();
            List<Integer> in = new ArrayList<>();
            List<Integer> post = new ArrayList<>();
            walk(randomTree, randomTree.root(), pre, in, post);
            assertEquals(pre, TreeTraversal.preorder(randomTree));
            assertEquals(in, TreeTraversal.inorder(randomTree));
            assertEquals(post, TreeTraversal.postorder(randomTree));
            var rebuilt = TreeTraversal.buildFromPreorderInorder(
                    pre.stream().mapToInt(Integer::intValue).toArray(), in.stream().mapToInt(Integer::intValue).toArray());
            assertEquals(randomTree.root(), rebuilt.root());
            assertArrayEquals(left, rebuilt.left());
            assertArrayEquals(right, rebuilt.right());
        }
    }

    private static void walk(BinaryTree tree, int u, List<Integer> pre, List<Integer> in, List<Integer> post) {
        if (u < 0) return;
        pre.add(u);
        walk(tree, tree.left()[u], pre, in, post);
        in.add(u);
        walk(tree, tree.right()[u], pre, in, post);
        post.add(u);
    }
}
