package algorithms.strings;

import java.util.ArrayList;
import java.util.HashSet;
import java.util.List;
import java.util.Set;
import java.util.concurrent.ThreadLocalRandom;

/** Polynomial hash modulo the Mersenne prime 2^61 − 1 with a random base; get(l, r) hashes s[l, r). */
public final class StringHash {

    public static final long MOD = (1L << 61) - 1;
    private final long base;
    private final long[] prefix;
    private final long[] power;

    public StringHash(String s) {
        this(s, randomBase());
    }

    public StringHash(String s, long base) {
        this.base = base;
        prefix = new long[s.length() + 1];
        power = new long[s.length() + 1];
        power[0] = 1;
        for (int i = 0; i < s.length(); i++) {
            prefix[i + 1] = add(mul(prefix[i], base), s.charAt(i) + 1L);
            power[i + 1] = mul(power[i], base);
        }
    }

    public static long mul(long a, long b) {
        long high = Math.unsignedMultiplyHigh(a, b);
        long low = a * b;
        long result = (low & MOD) + ((high << 3) | (low >>> 61));
        return result >= MOD ? result - MOD : result;
    }

    public static long randomBase() {
        return 1000 + ThreadLocalRandom.current().nextLong(MOD - 2000);
    }

    public long base() {
        return base;
    }

    public int length() {
        return prefix.length - 1;
    }

    public long get(int left, int right) {
        return sub(prefix[right], mul(prefix[left], power[right - left]));
    }

    /** Every start position of pattern in text (Rabin–Karp). */
    public static List<Integer> rabinKarp(String text, String pattern) {
        List<Integer> found = new ArrayList<>();
        if (pattern.isEmpty() || pattern.length() > text.length()) return found;
        long b = randomBase();
        StringHash t = new StringHash(text, b);
        long target = new StringHash(pattern, b).get(0, pattern.length());
        for (int i = 0; i + pattern.length() <= text.length(); i++) {
            if (t.get(i, i + pattern.length()) == target) found.add(i);
        }
        return found;
    }

    /** Length of the longest common prefix of the suffixes starting at i and j. */
    public int longestCommonPrefix(int i, int j) {
        int low = 0;
        int high = length() - Math.max(i, j);
        while (low < high) {
            int mid = (low + high + 1) / 2;
            if (get(i, i + mid) == get(j, j + mid)) low = mid;
            else high = mid - 1;
        }
        return low;
    }

    /** Lexicographic comparison of s[l1, r1) and s[l2, r2): −1, 0 or 1. */
    public int compareSubstrings(String s, int l1, int r1, int l2, int r2) {
        int len1 = r1 - l1;
        int len2 = r2 - l2;
        int common = Math.min(longestCommonPrefix(l1, l2), Math.min(len1, len2));
        if (common == len1 || common == len2) return Integer.compare(len1, len2);
        return s.charAt(l1 + common) < s.charAt(l2 + common) ? -1 : 1;
    }

    /** Length of the longest substring that occurs at least twice (occurrences may overlap). */
    public static int longestRepeatedSubstring(String s) {
        StringHash h = new StringHash(s);
        int low = 0;
        int high = Math.max(0, s.length() - 1);
        while (low < high) {
            int mid = (low + high + 1) / 2;
            if (repeats(h, s.length(), mid)) low = mid;
            else high = mid - 1;
        }
        return low;
    }

    private static boolean repeats(StringHash h, int n, int length) {
        Set<Long> seen = new HashSet<>();
        for (int i = 0; i + length <= n; i++) {
            if (!seen.add(h.get(i, i + length))) return true;
        }
        return false;
    }

    private static long add(long a, long b) {
        long result = a + b;
        return result >= MOD ? result - MOD : result;
    }

    private static long sub(long a, long b) {
        return a >= b ? a - b : a + MOD - b;
    }
}
