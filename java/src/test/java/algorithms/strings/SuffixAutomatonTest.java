package algorithms.strings;

import static algorithms.strings.StringHashTest.randomString;
import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertFalse;
import static org.junit.jupiter.api.Assertions.assertTrue;

import java.util.HashSet;
import java.util.Random;
import java.util.Set;
import org.junit.jupiter.api.Test;

class SuffixAutomatonTest {

    @Test
    void abcbc() {
        SuffixAutomaton sam = new SuffixAutomaton("abcbc");
        assertEquals(8, sam.size());
        assertEquals(12, sam.countDistinctSubstrings());
        assertEquals(2, sam.countOccurrences("bc"));
        assertEquals(2, sam.firstOccurrence("cb"));
        assertFalse(sam.contains("ca"));
    }

    @Test
    void queriesMatchBruteForce() {
        Random random = new Random(7001);
        for (int iteration = 0; iteration < 300; iteration++) {
            int alphabet = 1 + random.nextInt(3);
            String s = randomString(random, random.nextInt(30), alphabet);
            SuffixAutomaton sam = new SuffixAutomaton(s, alphabet, 'a');
            assertTrue(sam.size() <= Math.max(2, 2 * s.length() - 1));
            Set<String> all = new HashSet<>();
            for (int i = 0; i < s.length(); i++) {
                for (int len = 1; i + len <= s.length(); len++) all.add(s.substring(i, i + len));
            }
            assertEquals(all.size(), sam.countDistinctSubstrings());
            for (int query = 0; query < 20; query++) {
                String pattern = randomString(random, 1 + random.nextInt(4), alphabet);
                long occurrences = 0;
                int first = -1;
                for (int i = 0; i + pattern.length() <= s.length(); i++) {
                    if (!s.startsWith(pattern, i)) continue;
                    occurrences++;
                    if (first < 0) first = i;
                }
                assertEquals(occurrences > 0, sam.contains(pattern));
                assertEquals(occurrences, sam.countOccurrences(pattern));
                assertEquals(first, sam.firstOccurrence(pattern));
            }
            String t = randomString(random, random.nextInt(30), alphabet);
            int best = 0;
            for (int i = 0; i < t.length(); i++) {
                for (int len = 1; i + len <= t.length(); len++) {
                    if (all.contains(t.substring(i, i + len))) best = Math.max(best, len);
                }
            }
            assertEquals(best, sam.longestCommonSubstring(t));
        }
    }
}
