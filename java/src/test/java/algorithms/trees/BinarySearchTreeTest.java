package algorithms.trees;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertFalse;
import static org.junit.jupiter.api.Assertions.assertTrue;

import algorithms.trees.TreeTraversal.BinaryTree;
import java.util.ArrayList;
import java.util.List;
import java.util.OptionalLong;
import java.util.Random;
import java.util.TreeSet;
import org.junit.jupiter.api.Test;

class BinarySearchTreeTest {

    @Test
    void operationsMatchTreeSet() {
        BinarySearchTree bst = new BinarySearchTree();
        for (long key : new long[] {50, 30, 70, 20, 40, 60, 80}) assertTrue(bst.insert(key));
        assertFalse(bst.insert(40));
        assertEquals(3, bst.height());
        assertTrue(bst.contains(60));
        assertEquals(OptionalLong.of(50), bst.lowerBound(45));
        assertTrue(bst.lowerBound(81).isEmpty());
        assertTrue(bst.remove(50));
        assertEquals(List.of(20L, 30L, 40L, 60L, 70L, 80L), bst.sortedKeys());
        assertFalse(bst.remove(50));
        BinarySearchTree chain = new BinarySearchTree();
        for (long key = 1; key <= 1000; key++) chain.insert(key);
        assertEquals(1000, chain.height());
        Random random = new Random(411);
        BinarySearchTree tree = new BinarySearchTree();
        TreeSet<Long> reference = new TreeSet<>();
        for (int step = 0; step < 20000; step++) {
            long key = random.nextInt(500);
            switch (random.nextInt(4)) {
                case 0, 1 -> assertEquals(reference.add(key), tree.insert(key));
                case 2 -> assertEquals(reference.remove(key), tree.remove(key));
                default -> {
                    assertEquals(reference.contains(key), tree.contains(key));
                    Long expected = reference.ceiling(key);
                    assertEquals(expected == null ? OptionalLong.empty() : OptionalLong.of(expected), tree.lowerBound(key));
                }
            }
            assertEquals(reference.size(), tree.size());
        }
        assertEquals(new ArrayList<>(reference), tree.sortedKeys());
    }

    @Test
    void validation() {
        var tree = new BinaryTree(new int[] {1, -1, -1}, new int[] {2, -1, -1}, 0);
        assertTrue(BinarySearchTree.isValid(tree, new long[] {5, 3, 8}));
        assertFalse(BinarySearchTree.isValid(tree, new long[] {5, 6, 8}));
        assertFalse(BinarySearchTree.isValid(tree, new long[] {5, 3, 5}));
        var deep = new BinaryTree(new int[] {1, -1, -1, -1}, new int[] {-1, 2, -1, -1}, 0);
        assertFalse(BinarySearchTree.isValid(deep, new long[] {10, 5, 12, 0}));
    }
}
