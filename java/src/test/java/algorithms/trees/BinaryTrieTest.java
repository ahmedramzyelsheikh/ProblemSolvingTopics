package algorithms.trees;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertFalse;
import static org.junit.jupiter.api.Assertions.assertThrows;
import static org.junit.jupiter.api.Assertions.assertTrue;

import java.util.ArrayList;
import java.util.List;
import java.util.Random;
import org.junit.jupiter.api.Test;

class BinaryTrieTest {

    @Test
    void answersXorQueries() {
        BinaryTrie trie = new BinaryTrie(4);
        for (long x : new long[] {3, 10, 5, 9}) trie.insert(x);
        assertEquals(11, trie.maxXor(2));
        assertEquals(1, trie.minXor(2));
        assertEquals(2, trie.countXorLess(0, 6));
        assertEquals(4, trie.countXorLess(2, 100));
        assertTrue(trie.remove(9));
        assertFalse(trie.remove(9));
        assertEquals(3, trie.size());
        assertThrows(IllegalArgumentException.class, () -> trie.insert(16));
        assertThrows(IllegalStateException.class, () -> new BinaryTrie(4).maxXor(1));
        Random random = new Random(471);
        BinaryTrie randomTrie = new BinaryTrie(10);
        List<Long> stored = new ArrayList<>();
        for (int step = 0; step < 4000; step++) {
            long x = random.nextInt(1024);
            int op = random.nextInt(4);
            if (op == 0) {
                randomTrie.insert(x);
                stored.add(x);
            } else if (op == 1) {
                assertEquals(stored.remove(Long.valueOf(x)), randomTrie.remove(x));
            } else {
                assertEquals(stored.size(), randomTrie.size());
                assertEquals(stored.contains(x), randomTrie.contains(x));
                long limit = random.nextInt(1100);
                int less = 0;
                long best = -1;
                long worst = Long.MAX_VALUE;
                for (long y : stored) {
                    if ((x ^ y) < limit) less++;
                    best = Math.max(best, x ^ y);
                    worst = Math.min(worst, x ^ y);
                }
                assertEquals(less, randomTrie.countXorLess(x, limit));
                if (stored.isEmpty()) continue;
                assertEquals(best, randomTrie.maxXor(x));
                assertEquals(worst, randomTrie.minXor(x));
            }
        }
    }
}
