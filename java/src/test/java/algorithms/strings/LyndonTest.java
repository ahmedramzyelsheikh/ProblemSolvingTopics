package algorithms.strings;

import static algorithms.strings.StringHashTest.randomString;
import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertFalse;
import static org.junit.jupiter.api.Assertions.assertTrue;

import java.util.ArrayList;
import java.util.Collections;
import java.util.HashSet;
import java.util.List;
import java.util.Random;
import java.util.Set;
import org.junit.jupiter.api.Test;

class LyndonTest {

    private static String asString(int[] word) {
        StringBuilder builder = new StringBuilder();
        for (int x : word) builder.append((char) ('a' + x));
        return builder.toString();
    }

    @Test
    void classicExamples() {
        assertTrue(Lyndon.isLyndon("aab"));
        assertFalse(Lyndon.isLyndon("abab"));
        assertEquals(List.of("abb", "aabb", "aab"), Lyndon.factorization("abbaabbaab"));
        assertEquals(List.of("c", "b", "ab", "a"), Lyndon.factorization("cbaba"));
    }

    @Test
    void duvalMatchesGreedyLongestLyndonPrefix() {
        Random random = new Random(9001);
        for (int iteration = 0; iteration < 400; iteration++) {
            String s = randomString(random, random.nextInt(25), 1 + random.nextInt(3));
            List<String> expected = new ArrayList<>();
            for (int i = 0; i < s.length();) {
                int best = 1;
                for (int len = 1; i + len <= s.length(); len++) {
                    if (Lyndon.isLyndon(s.substring(i, i + len))) best = len;
                }
                expected.add(s.substring(i, i + best));
                i += best;
            }
            List<String> factors = Lyndon.factorization(s);
            assertEquals(expected, factors);
            for (int i = 0; i + 1 < factors.size(); i++) assertTrue(factors.get(i).compareTo(factors.get(i + 1)) >= 0);
        }
    }

    @Test
    void wordGenerationAndDeBruijn() {
        for (int k = 1; k <= 3; k++) {
            for (int n = 1; n <= 6; n++) {
                List<String> expected = new ArrayList<>();
                for (int length = 1; length <= n; length++) {
                    int total = (int) Math.pow(k, length);
                    for (int code = 0; code < total; code++) {
                        int[] word = new int[length];
                        for (int i = length - 1, c = code; i >= 0; i--, c /= k) word[i] = c % k;
                        if (Lyndon.isLyndon(asString(word))) expected.add(asString(word));
                    }
                }
                Collections.sort(expected);
                List<String> actual = new ArrayList<>();
                for (int[] w : Lyndon.words(k, n)) actual.add(asString(w));
                assertEquals(expected, actual);

                int[] sequence = Lyndon.deBruijn(k, n);
                int power = (int) Math.pow(k, n);
                assertEquals(power, sequence.length);
                Set<String> windows = new HashSet<>();
                for (int start = 0; start < power; start++) {
                    int[] window = new int[n];
                    for (int i = 0; i < n; i++) window[i] = sequence[(start + i) % power];
                    windows.add(asString(window));
                }
                assertEquals(power, windows.size());
            }
        }
    }
}
