package algorithms.trees;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertFalse;
import static org.junit.jupiter.api.Assertions.assertThrows;
import static org.junit.jupiter.api.Assertions.assertTrue;

import java.util.HashMap;
import java.util.Map;
import java.util.Random;
import org.junit.jupiter.api.Test;

class TrieTest {

    @Test
    void countsWordsAndPrefixes() {
        Trie trie = new Trie();
        for (String word : new String[] {"tea", "ten", "to", "inn", "tea"}) trie.insert(word);
        assertEquals(2, trie.count("tea"));
        assertEquals(0, trie.count("te"));
        assertEquals(3, trie.countPrefix("te"));
        assertEquals(5, trie.countPrefix(""));
        assertEquals(0, trie.countPrefix("x"));
        assertEquals(9, trie.nodeCount());
        assertTrue(trie.remove("tea"));
        assertEquals(1, trie.count("tea"));
        assertFalse(trie.remove("te"));
        assertThrows(IllegalArgumentException.class, () -> trie.insert("Tea"));
        Random random = new Random(461);
        Trie randomTrie = new Trie();
        Map<String, Integer> words = new HashMap<>();
        for (int step = 0; step < 5000; step++) {
            StringBuilder sb = new StringBuilder();
            int length = random.nextInt(5);
            for (int i = 0; i < length; i++) sb.append((char) ('a' + random.nextInt(3)));
            String s = sb.toString();
            int present = words.getOrDefault(s, 0);
            if (random.nextInt(3) == 0) {
                assertEquals(present > 0, randomTrie.remove(s));
                if (present > 0) words.put(s, present - 1);
            } else if (random.nextBoolean()) {
                randomTrie.insert(s);
                words.put(s, present + 1);
            } else {
                assertEquals(present, randomTrie.count(s));
                int withPrefix = 0;
                for (var entry : words.entrySet()) if (entry.getKey().startsWith(s)) withPrefix += entry.getValue();
                assertEquals(withPrefix, randomTrie.countPrefix(s));
            }
        }
    }
}
