package algorithms.strings;

import static algorithms.strings.StringHashTest.randomString;
import static org.junit.jupiter.api.Assertions.assertArrayEquals;
import static org.junit.jupiter.api.Assertions.assertEquals;

import java.util.Random;
import org.junit.jupiter.api.Test;

class ManacherTest {

    private static boolean naivePalindrome(String s, int left, int right) {
        for (int i = left, j = right - 1; i < j; i++, j--) {
            if (s.charAt(i) != s.charAt(j)) return false;
        }
        return true;
    }

    @Test
    void radiiMatchTheDefinition() {
        Manacher example = new Manacher("abacaba");
        assertArrayEquals(new int[] {1, 2, 1, 4, 1, 2, 1}, example.odd());
        assertArrayEquals(new int[7], example.even());
        Random random = new Random(4001);
        for (int iteration = 0; iteration < 300; iteration++) {
            String s = randomString(random, 1 + random.nextInt(30), 2);
            int n = s.length();
            Manacher m = new Manacher(s);
            int[] oddRadii = m.odd();
            int[] evenRadii = m.even();
            for (int i = 0; i < n; i++) {
                int odd = 0;
                while (i - odd >= 0 && i + odd < n && naivePalindrome(s, i - odd, i + odd + 1)) odd++;
                assertEquals(odd, oddRadii[i]);
                int even = 0;
                while (i - even - 1 >= 0 && i + even < n && naivePalindrome(s, i - even - 1, i + even + 1)) even++;
                assertEquals(even, evenRadii[i]);
            }
        }
    }

    @Test
    void longestCountAndChecks() {
        assertArrayEquals(new int[] {0, 3}, Manacher.longestPalindrome("babad"));
        assertArrayEquals(new int[] {1, 2}, Manacher.longestPalindrome("cbbd"));
        assertEquals(6, Manacher.countPalindromicSubstrings("aaa"));
        Random random = new Random(4002);
        for (int iteration = 0; iteration < 300; iteration++) {
            String s = randomString(random, 1 + random.nextInt(25), 2 + random.nextInt(2));
            int n = s.length();
            Manacher checker = new Manacher(s);
            long count = 0;
            int bestStart = 0;
            int bestLength = 0;
            for (int left = 0; left < n; left++) {
                for (int right = left + 1; right <= n; right++) {
                    boolean palindrome = naivePalindrome(s, left, right);
                    assertEquals(palindrome, checker.isPalindrome(left, right));
                    if (!palindrome) continue;
                    count++;
                    if (right - left > bestLength) {
                        bestStart = left;
                        bestLength = right - left;
                    }
                }
            }
            assertEquals(count, Manacher.countPalindromicSubstrings(s));
            assertArrayEquals(new int[] {bestStart, bestLength}, Manacher.longestPalindrome(s));
        }
    }
}
