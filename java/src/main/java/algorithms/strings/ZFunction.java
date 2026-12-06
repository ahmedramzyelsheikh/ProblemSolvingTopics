package algorithms.strings;

import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;

public final class ZFunction {

    private ZFunction() {
    }

    /** z[i] = length of the longest common prefix of s and s[i..]; by convention z[0] = n. */
    public static int[] compute(int[] s) {
        int n = s.length;
        int[] z = new int[n];
        if (n == 0) return z;
        z[0] = n;
        for (int i = 1, left = 0, right = 0; i < n; i++) {
            if (i < right) z[i] = Math.min(right - i, z[i - left]);
            while (i + z[i] < n && s[z[i]] == s[i + z[i]]) z[i]++;
            if (i + z[i] > right) {
                left = i;
                right = i + z[i];
            }
        }
        return z;
    }

    public static int[] compute(String s) {
        return compute(s.chars().toArray());
    }

    /** Every start position of pattern in text, using z of pattern + separator + text. */
    public static List<Integer> search(String text, String pattern) {
        List<Integer> found = new ArrayList<>();
        if (pattern.isEmpty()) return found;
        int[] z = compute(join(pattern, text));
        int m = pattern.length();
        for (int i = m + 1; i < z.length; i++) {
            if (z[i] >= m) found.add(i - m - 1);
        }
        return found;
    }

    /** For every position i of text: the longest common prefix of pattern and text[i..]. */
    public static int[] matchLengths(String text, String pattern) {
        int[] z = compute(join(pattern, text));
        return Arrays.copyOfRange(z, pattern.length() + 1, z.length);
    }

    /** The length of the shortest t with s = t repeated. */
    public static int smallestFullPeriod(String s) {
        int n = s.length();
        int[] z = compute(s);
        for (int p = 1; p < n; p++) {
            if (n % p == 0 && p + z[p] == n) return p;
        }
        return n;
    }

    private static int[] join(String pattern, String text) {
        int[] joined = new int[pattern.length() + text.length() + 1];
        for (int i = 0; i < pattern.length(); i++) joined[i] = pattern.charAt(i);
        joined[pattern.length()] = -1;
        for (int i = 0; i < text.length(); i++) joined[pattern.length() + 1 + i] = text.charAt(i);
        return joined;
    }
}
