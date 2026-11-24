package algorithms.coretechniques;

import static org.junit.jupiter.api.Assertions.assertArrayEquals;
import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertThrows;

import java.util.Arrays;
import java.util.HashSet;
import java.util.Random;
import java.util.Set;
import org.junit.jupiter.api.Test;

class SlidingWindowTest {

    @Test
    void windowMaximumAndMinimum() {
        long[] a = {1, 3, -1, -3, 5, 3, 6, 7};
        assertArrayEquals(new long[] {3, 3, 5, 5, 6, 7}, SlidingWindow.max(a, 3));
        assertArrayEquals(new long[] {-1, -3, -3, -3, 3, 3}, SlidingWindow.min(a, 3));
        assertArrayEquals(a, SlidingWindow.max(a, 1));
        assertThrows(IllegalArgumentException.class, () -> SlidingWindow.max(a, 0));
        assertThrows(IllegalArgumentException.class, () -> SlidingWindow.min(a, 9));
        Random random = new Random(5);
        for (int iteration = 0; iteration < 300; iteration++) {
            long[] b = new long[1 + random.nextInt(25)];
            for (int i = 0; i < b.length; i++) b[i] = random.nextInt(11) - 5;
            int k = 1 + random.nextInt(b.length);
            long[] expectedMax = new long[b.length - k + 1];
            long[] expectedMin = new long[b.length - k + 1];
            for (int i = 0; i + k <= b.length; i++) {
                expectedMax[i] = Arrays.stream(b, i, i + k).max().orElseThrow();
                expectedMin[i] = Arrays.stream(b, i, i + k).min().orElseThrow();
            }
            assertArrayEquals(expectedMax, SlidingWindow.max(b, k));
            assertArrayEquals(expectedMin, SlidingWindow.min(b, k));
        }
    }

    @Test
    void longestSubstringWithoutRepeatingCharacters() {
        assertEquals(3, SlidingWindow.longestUniqueSubstring("abcabcbb"));
        assertEquals(1, SlidingWindow.longestUniqueSubstring("bbbbb"));
        assertEquals(3, SlidingWindow.longestUniqueSubstring("pwwkew"));
        assertEquals(0, SlidingWindow.longestUniqueSubstring(""));
        assertEquals(2, SlidingWindow.longestUniqueSubstring("abba"));
        Random random = new Random(6);
        for (int iteration = 0; iteration < 300; iteration++) {
            StringBuilder builder = new StringBuilder();
            for (int i = random.nextInt(20); i > 0; i--) builder.append((char) ('a' + random.nextInt(4)));
            String s = builder.toString();
            int expected = 0;
            for (int l = 0; l < s.length(); l++) {
                Set<Character> seen = new HashSet<>();
                for (int r = l; r < s.length() && seen.add(s.charAt(r)); r++) expected = Math.max(expected, r - l + 1);
            }
            assertEquals(expected, SlidingWindow.longestUniqueSubstring(s));
        }
    }

    @Test
    void shortestSubarrayWithSumAtLeast() {
        assertEquals(2, SlidingWindow.shortestSubarrayWithSumAtLeast(new long[] {2, 3, 1, 2, 4, 3}, 7));
        assertEquals(0, SlidingWindow.shortestSubarrayWithSumAtLeast(new long[] {1, 1, 1}, 10));
        Random random = new Random(7);
        for (int iteration = 0; iteration < 300; iteration++) {
            long[] a = new long[random.nextInt(15)];
            for (int i = 0; i < a.length; i++) a[i] = 1 + random.nextInt(6);
            long target = 1 + random.nextInt(25);
            int expected = 0;
            for (int l = 0; l < a.length; l++) {
                long sum = 0;
                for (int r = l; r < a.length; r++) {
                    sum += a[r];
                    if (sum >= target && (expected == 0 || r - l + 1 < expected)) expected = r - l + 1;
                }
            }
            assertEquals(expected, SlidingWindow.shortestSubarrayWithSumAtLeast(a, target));
        }
    }

    @Test
    void longestSubarrayWithRangeAtMost() {
        assertEquals(2, SlidingWindow.longestSubarrayWithRangeAtMost(new long[] {8, 2, 4, 7}, 4));
        assertEquals(4, SlidingWindow.longestSubarrayWithRangeAtMost(new long[] {10, 1, 2, 4, 7, 2}, 5));
        Random random = new Random(8);
        for (int iteration = 0; iteration < 300; iteration++) {
            long[] a = new long[random.nextInt(20)];
            for (int i = 0; i < a.length; i++) a[i] = random.nextInt(15);
            long limit = random.nextInt(8);
            int expected = 0;
            for (int l = 0; l < a.length; l++) {
                long low = a[l];
                long high = a[l];
                for (int r = l; r < a.length; r++) {
                    low = Math.min(low, a[r]);
                    high = Math.max(high, a[r]);
                    if (high - low <= limit) expected = Math.max(expected, r - l + 1);
                }
            }
            assertEquals(expected, SlidingWindow.longestSubarrayWithRangeAtMost(a, limit));
        }
    }

    @Test
    void countSubarraysWithAtMostAndExactlyKDistinct() {
        assertEquals(7, SlidingWindow.countSubarraysWithExactlyKDistinct(new long[] {1, 2, 1, 2, 3}, 2));
        assertEquals(3, SlidingWindow.countSubarraysWithExactlyKDistinct(new long[] {1, 2, 1, 3, 4}, 3));
        Random random = new Random(9);
        for (int iteration = 0; iteration < 300; iteration++) {
            long[] a = new long[random.nextInt(15)];
            for (int i = 0; i < a.length; i++) a[i] = random.nextInt(4);
            int k = random.nextInt(5);
            long atMost = 0;
            long exactly = 0;
            for (int l = 0; l < a.length; l++) {
                Set<Long> seen = new HashSet<>();
                for (int r = l; r < a.length; r++) {
                    seen.add(a[r]);
                    if (seen.size() <= k) atMost++;
                    if (seen.size() == k) exactly++;
                }
            }
            assertEquals(atMost, SlidingWindow.countSubarraysWithAtMostKDistinct(a, k));
            assertEquals(exactly, SlidingWindow.countSubarraysWithExactlyKDistinct(a, k));
        }
    }
}
