package algorithms.strings;

import java.util.ArrayList;
import java.util.Collections;
import java.util.List;

public final class PrefixFunction {

    private PrefixFunction() {
    }

    /** pi[i] = length of the longest proper prefix of s[0..i] that is also a suffix of it. */
    public static int[] compute(String s) {
        int[] pi = new int[s.length()];
        for (int i = 1; i < s.length(); i++) {
            int k = pi[i - 1];
            while (k > 0 && s.charAt(i) != s.charAt(k)) k = pi[k - 1];
            if (s.charAt(i) == s.charAt(k)) k++;
            pi[i] = k;
        }
        return pi;
    }

    /** Knuth–Morris–Pratt: every start position of pattern in text. */
    public static List<Integer> kmpSearch(String text, String pattern) {
        List<Integer> found = new ArrayList<>();
        int m = pattern.length();
        if (m == 0) return found;
        int[] pi = compute(pattern);
        int k = 0;
        for (int i = 0; i < text.length(); i++) {
            while (k > 0 && (k == m || text.charAt(i) != pattern.charAt(k))) k = pi[k - 1];
            if (text.charAt(i) == pattern.charAt(k)) k++;
            if (k == m) found.add(i - m + 1);
        }
        return found;
    }

    /** count[len] = occurrences of the prefix of length len in s (count[0] = n + 1). */
    public static long[] countPrefixOccurrences(String s) {
        int n = s.length();
        int[] pi = compute(s);
        long[] count = new long[n + 1];
        for (int i = 0; i < n; i++) count[pi[i]]++;
        for (int len = n; len > 0; len--) count[pi[len - 1]] += count[len];
        for (int len = 0; len <= n; len++) count[len]++;
        return count;
    }

    /** Every border length (proper prefix that is also a suffix), increasing. */
    public static List<Integer> borders(String s) {
        List<Integer> result = new ArrayList<>();
        if (s.isEmpty()) return result;
        int[] pi = compute(s);
        for (int k = pi[s.length() - 1]; k > 0; k = pi[k - 1]) result.add(k);
        Collections.reverse(result);
        return result;
    }

    /** The smallest p &gt; 0 with s[i] == s[i + p] for every valid i. */
    public static int shortestPeriod(String s) {
        return s.isEmpty() ? 0 : s.length() - compute(s)[s.length() - 1];
    }

    /** next[state][c]: the longest prefix of pattern that is a suffix of (prefix of length state) + c. */
    public static int[][] automaton(String pattern, int alphabet, char first) {
        int m = pattern.length();
        int[] pi = compute(pattern);
        int[][] next = new int[m + 1][alphabet];
        for (int state = 0; state <= m; state++) {
            for (int c = 0; c < alphabet; c++) {
                if (state < m && pattern.charAt(state) - first == c) next[state][c] = state + 1;
                else if (state > 0) next[state][c] = next[pi[state - 1]][c];
            }
        }
        return next;
    }
}
