package algorithms.strings;

import static algorithms.strings.StringHashTest.randomString;
import static org.junit.jupiter.api.Assertions.assertArrayEquals;
import static org.junit.jupiter.api.Assertions.assertEquals;

import java.util.ArrayList;
import java.util.List;
import java.util.Random;
import org.junit.jupiter.api.Test;

class PrefixFunctionTest {

    private static boolean isBorder(String s, int length) {
        return s.regionMatches(0, s, s.length() - length, length);
    }

    @Test
    void prefixFunctionMatchesTheDefinition() {
        assertArrayEquals(new int[] {0, 1, 0, 1, 2, 2, 3}, PrefixFunction.compute("aabaaab"));
        Random random = new Random(2001);
        for (int iteration = 0; iteration < 300; iteration++) {
            String s = randomString(random, random.nextInt(30), 2);
            int[] pi = PrefixFunction.compute(s);
            for (int i = 0; i < s.length(); i++) {
                String prefix = s.substring(0, i + 1);
                int expected = 0;
                for (int k = 1; k <= i; k++) {
                    if (isBorder(prefix, k)) expected = k;
                }
                assertEquals(expected, pi[i]);
            }
        }
    }

    @Test
    void searchCountsBordersAndPeriods() {
        assertEquals(List.of(0, 2, 4), PrefixFunction.kmpSearch("abababa", "aba"));
        assertEquals(List.of(1, 3), PrefixFunction.borders("abacaba"));
        assertEquals(3, PrefixFunction.shortestPeriod("abcabca"));
        Random random = new Random(2002);
        for (int iteration = 0; iteration < 300; iteration++) {
            String text = randomString(random, random.nextInt(40), 2);
            String pattern = randomString(random, 1 + random.nextInt(4), 2);
            List<Integer> expected = new ArrayList<>();
            for (int i = 0; i + pattern.length() <= text.length(); i++) {
                if (text.startsWith(pattern, i)) expected.add(i);
            }
            assertEquals(expected, PrefixFunction.kmpSearch(text, pattern));

            String s = randomString(random, 1 + random.nextInt(20), 2);
            long[] count = PrefixFunction.countPrefixOccurrences(s);
            for (int len = 1; len <= s.length(); len++) {
                long occurrences = 0;
                for (int i = 0; i + len <= s.length(); i++) {
                    if (s.regionMatches(i, s, 0, len)) occurrences++;
                }
                assertEquals(occurrences, count[len]);
            }
            List<Integer> expectedBorders = new ArrayList<>();
            for (int k = 1; k < s.length(); k++) {
                if (isBorder(s, k)) expectedBorders.add(k);
            }
            assertEquals(expectedBorders, PrefixFunction.borders(s));
            int period = s.length();
            for (int p = s.length(); p >= 1; p--) {
                boolean ok = true;
                for (int i = 0; i + p < s.length(); i++) ok &= s.charAt(i) == s.charAt(i + p);
                if (ok) period = p;
            }
            assertEquals(period, PrefixFunction.shortestPeriod(s));
        }
    }

    @Test
    void automatonTracksTheLongestPrefixThatIsASuffix() {
        Random random = new Random(2003);
        for (int iteration = 0; iteration < 200; iteration++) {
            String pattern = randomString(random, 1 + random.nextInt(6), 3);
            String text = randomString(random, random.nextInt(30), 3);
            int[][] next = PrefixFunction.automaton(pattern, 3, 'a');
            int state = 0;
            for (int i = 0; i < text.length(); i++) {
                state = next[state][text.charAt(i) - 'a'];
                String read = text.substring(0, i + 1);
                int expected = 0;
                for (int k = 1; k <= Math.min(pattern.length(), read.length()); k++) {
                    if (read.regionMatches(read.length() - k, pattern, 0, k)) expected = k;
                }
                assertEquals(expected, state);
            }
        }
    }
}
