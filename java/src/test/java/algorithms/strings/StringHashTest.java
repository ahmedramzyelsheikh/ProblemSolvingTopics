package algorithms.strings;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertTrue;

import java.util.ArrayList;
import java.util.List;
import java.util.Random;
import org.junit.jupiter.api.Test;

class StringHashTest {

    static String randomString(Random random, int length, int alphabet) {
        StringBuilder builder = new StringBuilder();
        for (int i = 0; i < length; i++) builder.append((char) ('a' + random.nextInt(alphabet)));
        return builder.toString();
    }

    @Test
    void substringHashesAreEqualExactlyWhenSubstringsAre() {
        Random random = new Random(1001);
        for (int iteration = 0; iteration < 100; iteration++) {
            String s = randomString(random, 1 + random.nextInt(30), 2);
            StringHash h = new StringHash(s);
            for (int l1 = 0; l1 < s.length(); l1++) {
                for (int r1 = l1 + 1; r1 <= s.length(); r1++) {
                    int l2 = random.nextInt(s.length() - (r1 - l1) + 1);
                    int r2 = l2 + (r1 - l1);
                    assertEquals(s.substring(l1, r1).equals(s.substring(l2, r2)), h.get(l1, r1) == h.get(l2, r2));
                }
            }
        }
    }

    @Test
    void rabinKarpFindsEveryOccurrence() {
        assertEquals(List.of(0, 2, 4), StringHash.rabinKarp("abababa", "aba"));
        assertTrue(StringHash.rabinKarp("abc", "abcd").isEmpty());
        Random random = new Random(1002);
        for (int iteration = 0; iteration < 300; iteration++) {
            String text = randomString(random, random.nextInt(40), 2);
            String pattern = randomString(random, 1 + random.nextInt(4), 2);
            List<Integer> expected = new ArrayList<>();
            for (int i = 0; i + pattern.length() <= text.length(); i++) {
                if (text.startsWith(pattern, i)) expected.add(i);
            }
            assertEquals(expected, StringHash.rabinKarp(text, pattern));
        }
    }

    @Test
    void longestCommonPrefixAndComparison() {
        Random random = new Random(1003);
        for (int iteration = 0; iteration < 200; iteration++) {
            String s = randomString(random, 1 + random.nextInt(40), 2);
            StringHash h = new StringHash(s);
            for (int query = 0; query < 30; query++) {
                int i = random.nextInt(s.length());
                int j = random.nextInt(s.length());
                int expected = 0;
                while (Math.max(i, j) + expected < s.length() && s.charAt(i + expected) == s.charAt(j + expected)) expected++;
                assertEquals(expected, h.longestCommonPrefix(i, j));
                int r1 = i + 1 + random.nextInt(s.length() - i);
                int r2 = j + 1 + random.nextInt(s.length() - j);
                int naive = Integer.signum(s.substring(i, r1).compareTo(s.substring(j, r2)));
                assertEquals(naive, h.compareSubstrings(s, i, r1, j, r2));
            }
        }
    }

    @Test
    void longestRepeatedSubstring() {
        assertEquals(3, StringHash.longestRepeatedSubstring("banana"));
        assertEquals(0, StringHash.longestRepeatedSubstring("abcd"));
        assertEquals(3, StringHash.longestRepeatedSubstring("aaaa"));
        Random random = new Random(1004);
        for (int iteration = 0; iteration < 200; iteration++) {
            String s = randomString(random, random.nextInt(25), 3);
            int expected = 0;
            for (int i = 0; i < s.length(); i++) {
                for (int j = i + 1; j < s.length(); j++) {
                    int k = 0;
                    while (j + k < s.length() && s.charAt(i + k) == s.charAt(j + k)) k++;
                    expected = Math.max(expected, k);
                }
            }
            assertEquals(expected, StringHash.longestRepeatedSubstring(s));
        }
    }
}
