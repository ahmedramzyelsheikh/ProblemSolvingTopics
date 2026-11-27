package algorithms.advancedtrees;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertFalse;
import static org.junit.jupiter.api.Assertions.assertThrows;
import static org.junit.jupiter.api.Assertions.assertTrue;

import java.util.ArrayList;
import java.util.OptionalLong;
import java.util.Random;
import java.util.TreeSet;
import org.junit.jupiter.api.Test;

class SplayTreeTest {

    @Test
    void behavesLikeASortedSet() {
        SplayTree small = new SplayTree();
        for (long key : new long[] {5, 1, 9, 3, 7}) assertTrue(small.insert(key));
        assertFalse(small.insert(3));
        assertEquals(5, small.kth(2));
        assertEquals(4, small.countLess(8));
        assertEquals(OptionalLong.of(7), small.lowerBound(6));
        assertEquals(OptionalLong.empty(), small.lowerBound(10));
        assertTrue(small.erase(5));
        assertFalse(small.contains(5));
        assertThrows(IndexOutOfBoundsException.class, () -> small.kth(4));
        Random random = new Random(815);
        for (int iteration = 0; iteration < 60; iteration++) {
            SplayTree tree = new SplayTree();
            TreeSet<Long> plain = new TreeSet<>();
            int range = 1 + random.nextInt(200);
            for (int step = 0; step < 500; step++) {
                long key = random.nextInt(range) - range / 2;
                switch (random.nextInt(6)) {
                    case 0, 1 -> assertEquals(plain.add(key), tree.insert(key));
                    case 2 -> assertEquals(plain.remove(key), tree.erase(key));
                    case 3 -> assertEquals(plain.contains(key), tree.contains(key));
                    case 4 -> {
                        assertEquals(plain.headSet(key).size(), tree.countLess(key));
                        Long ceiling = plain.ceiling(key);
                        assertEquals(ceiling == null ? OptionalLong.empty() : OptionalLong.of(ceiling), tree.lowerBound(key));
                    }
                    default -> {
                        if (!plain.isEmpty()) {
                            int k = random.nextInt(plain.size());
                            assertEquals(new ArrayList<>(plain).get(k), tree.kth(k));
                        }
                    }
                }
                assertEquals(plain.size(), tree.size());
            }
        }
        SplayTree sorted = new SplayTree();
        for (long key = 0; key < 100000; key++) sorted.insert(key);
        for (long key = 0; key < 100000; key += 7) assertTrue(sorted.contains(key));
    }
}
