package algorithms.strings;

import static algorithms.strings.StringHashTest.randomString;
import static org.junit.jupiter.api.Assertions.assertArrayEquals;
import static org.junit.jupiter.api.Assertions.assertEquals;

import java.util.Map;
import java.util.Random;
import java.util.TreeMap;
import org.junit.jupiter.api.Test;

class PalindromicTreeTest {

    private static boolean isPalindrome(String t) {
        return new StringBuilder(t).reverse().toString().equals(t);
    }

    @Test
    void eertree() {
        PalindromicTree tree = new PalindromicTree();
        for (char c : "eertree".toCharArray()) tree.add(c);
        assertEquals(7, tree.distinctPalindromes());
        assertArrayEquals(new int[] {1, 2, 1, 1, 3, 5, 7}, tree.longestSuffixPalindromes());
    }

    @Test
    void matchesBruteForce() {
        Random random = new Random(8001);
        for (int iteration = 0; iteration < 300; iteration++) {
            int alphabet = 1 + random.nextInt(3);
            String s = randomString(random, random.nextInt(30), alphabet);
            PalindromicTree tree = new PalindromicTree(alphabet, 'a');
            int created = 0;
            for (char c : s.toCharArray()) {
                if (tree.add(c)) created++;
            }
            Map<String, Long> expected = new TreeMap<>();
            int[] longest = new int[s.length()];
            int[] ending = new int[s.length()];
            for (int i = 0; i < s.length(); i++) {
                for (int len = 1; i + len <= s.length(); len++) {
                    String t = s.substring(i, i + len);
                    if (!isPalindrome(t)) continue;
                    expected.merge(t, 1L, Long::sum);
                    int end = i + len - 1;
                    longest[end] = Math.max(longest[end], len);
                    ending[end]++;
                }
            }
            assertEquals(expected.size(), tree.distinctPalindromes());
            assertEquals(expected.size(), created);
            long[] occurrences = tree.occurrences();
            Map<String, Long> actual = new TreeMap<>();
            for (int node = 2; node < tree.size(); node++) actual.put(tree.palindrome(node), occurrences[node]);
            assertEquals(expected, actual);
            assertArrayEquals(longest, tree.longestSuffixPalindromes());
            assertArrayEquals(ending, tree.palindromesEndingAt());
        }
    }
}
