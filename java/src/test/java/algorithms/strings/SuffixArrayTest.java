package algorithms.strings;

import static algorithms.strings.StringHashTest.randomString;
import static org.junit.jupiter.api.Assertions.assertArrayEquals;
import static org.junit.jupiter.api.Assertions.assertEquals;

import java.util.Random;
import java.util.TreeSet;
import java.util.stream.IntStream;
import org.junit.jupiter.api.Test;

class SuffixArrayTest {

    @Test
    void banana() {
        assertArrayEquals(new int[] {5, 3, 1, 0, 4, 2}, SuffixArray.build("banana"));
        assertArrayEquals(new int[] {1, 3, 0, 0, 2}, SuffixArray.lcp("banana", SuffixArray.build("banana")));
        assertEquals(0, SuffixArray.build("").length);
        assertEquals(15, SuffixArray.countDistinctSubstrings("banana"));
    }

    @Test
    void suffixArrayLcpAndCountsMatchSorting() {
        Random random = new Random(6001);
        for (int iteration = 0; iteration < 300; iteration++) {
            String s = randomString(random, 1 + random.nextInt(40), 1 + random.nextInt(3));
            int n = s.length();
            int[] expected = IntStream.range(0, n).boxed().sorted((a, b) -> s.substring(a).compareTo(s.substring(b)))
                    .mapToInt(Integer::intValue).toArray();
            int[] sa = SuffixArray.build(s);
            assertArrayEquals(expected, sa);
            int[] lcp = SuffixArray.lcp(s, sa);
            for (int i = 0; i + 1 < n; i++) {
                int k = 0;
                while (sa[i] + k < n && sa[i + 1] + k < n && s.charAt(sa[i] + k) == s.charAt(sa[i + 1] + k)) k++;
                assertEquals(k, lcp[i]);
            }
            String pattern = randomString(random, 1 + random.nextInt(3), 2);
            int occurrences = 0;
            for (int i = 0; i + pattern.length() <= n; i++) {
                if (s.startsWith(pattern, i)) occurrences++;
            }
            assertEquals(occurrences, SuffixArray.countOccurrences(s, sa, pattern));
        }
    }

    @Test
    void distinctKthAndLongestCommonSubstring() {
        Random random = new Random(6002);
        for (int iteration = 0; iteration < 200; iteration++) {
            String s = randomString(random, 1 + random.nextInt(15), 2 + random.nextInt(2));
            TreeSet<String> all = new TreeSet<>();
            for (int i = 0; i < s.length(); i++) {
                for (int len = 1; i + len <= s.length(); len++) all.add(s.substring(i, i + len));
            }
            assertEquals(all.size(), SuffixArray.countDistinctSubstrings(s));
            long k = 1;
            for (String t : all) assertEquals(t, SuffixArray.kthDistinctSubstring(s, k++));
            assertEquals("", SuffixArray.kthDistinctSubstring(s, k));

            String a = randomString(random, random.nextInt(15), 2);
            String b = randomString(random, random.nextInt(15), 2);
            int best = 0;
            for (int i = 0; i < a.length(); i++) {
                for (int j = 0; j < b.length(); j++) {
                    int len = 0;
                    while (i + len < a.length() && j + len < b.length() && a.charAt(i + len) == b.charAt(j + len)) len++;
                    best = Math.max(best, len);
                }
            }
            assertEquals(best, SuffixArray.longestCommonSubstring(a, b));
        }
    }
}
