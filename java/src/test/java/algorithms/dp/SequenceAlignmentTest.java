package algorithms.dp;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertTrue;

import java.util.Random;
import org.junit.jupiter.api.Test;

class SequenceAlignmentTest {

    private static boolean isSubsequence(String small, String big) {
        int i = 0;
        for (char ch : big.toCharArray()) if (i < small.length() && small.charAt(i) == ch) i++;
        return i == small.length();
    }

    private static int bruteEdit(String a, String b) {
        if (a.isEmpty()) return b.length();
        if (b.isEmpty()) return a.length();
        if (a.charAt(0) == b.charAt(0)) return bruteEdit(a.substring(1), b.substring(1));
        return 1 + Math.min(bruteEdit(a.substring(1), b.substring(1)), Math.min(bruteEdit(a.substring(1), b), bruteEdit(a, b.substring(1))));
    }

    @Test
    void lcsAndEditDistanceMatchBruteForce() {
        assertEquals(4, SequenceAlignment.lcsLength("ABCBDAB", "BDCABA"));
        assertEquals("GTAB", SequenceAlignment.lcsString("AGGTAB", "GXTXAYB"));
        assertEquals(2, SequenceAlignment.editDistance("LOVE", "MOVIE"));
        assertEquals(3, SequenceAlignment.editDistance("", "abc"));
        assertEquals(4, SequenceAlignment.longestPalindromicSubsequence("bbbab"));
        Random random = new Random(904);
        for (int iteration = 0; iteration < 300; iteration++) {
            StringBuilder sa = new StringBuilder();
            StringBuilder sb = new StringBuilder();
            int la = random.nextInt(9);
            int lb = random.nextInt(9);
            for (int i = 0; i < la; i++) sa.append((char) ('a' + random.nextInt(3)));
            for (int i = 0; i < lb; i++) sb.append((char) ('a' + random.nextInt(3)));
            String a = sa.toString();
            String b = sb.toString();
            int best = 0;
            for (int mask = 0; mask < 1 << a.length(); mask++) {
                StringBuilder sub = new StringBuilder();
                for (int i = 0; i < a.length(); i++) if ((mask >> i & 1) == 1) sub.append(a.charAt(i));
                if (isSubsequence(sub.toString(), b)) best = Math.max(best, sub.length());
            }
            assertEquals(best, SequenceAlignment.lcsLength(a, b));
            String common = SequenceAlignment.lcsString(a, b);
            assertEquals(best, common.length());
            assertTrue(isSubsequence(common, a) && isSubsequence(common, b));
            assertEquals(bruteEdit(a, b), SequenceAlignment.editDistance(a, b));
        }
    }
}
