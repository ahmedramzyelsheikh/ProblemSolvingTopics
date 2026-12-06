package algorithms.strings;

import java.util.Arrays;

public final class SuffixArray {

    private SuffixArray() {
    }

    /** Suffix array by prefix doubling over cyclic shifts with counting sort, O(n log n). */
    public static int[] build(int[] s) {
        int[] values = Arrays.stream(s).distinct().sorted().toArray();
        int n = s.length + 1;
        int[] classes = new int[n];
        for (int i = 0; i + 1 < n; i++) classes[i] = Arrays.binarySearch(values, s[i]) + 1;
        int alphabet = values.length + 1;
        int[] order = new int[n];
        int[] count = new int[Math.max(alphabet, n)];
        for (int i = 0; i < n; i++) count[classes[i]]++;
        for (int c = 1; c < alphabet; c++) count[c] += count[c - 1];
        for (int i = n - 1; i >= 0; i--) order[--count[classes[i]]] = i;

        int[] shifted = new int[n];
        int[] nextClasses = new int[n];
        int classCount = alphabet;
        for (int half = 1; half < n; half *= 2) {
            for (int i = 0; i < n; i++) shifted[i] = (order[i] - half + n) % n;
            Arrays.fill(count, 0, classCount, 0);
            for (int i = 0; i < n; i++) count[classes[shifted[i]]]++;
            for (int c = 1; c < classCount; c++) count[c] += count[c - 1];
            for (int i = n - 1; i >= 0; i--) order[--count[classes[shifted[i]]]] = shifted[i];
            nextClasses[order[0]] = 0;
            classCount = 1;
            for (int i = 1; i < n; i++) {
                int a = order[i];
                int b = order[i - 1];
                if (classes[a] != classes[b] || classes[(a + half) % n] != classes[(b + half) % n]) classCount++;
                nextClasses[a] = classCount - 1;
            }
            int[] swap = classes;
            classes = nextClasses;
            nextClasses = swap;
            if (classCount == n) break;
        }
        return Arrays.copyOfRange(order, 1, n);
    }

    public static int[] build(String s) {
        return build(s.chars().toArray());
    }

    /** Kasai: lcp[i] = longest common prefix of the suffixes sa[i] and sa[i + 1], O(n). */
    public static int[] lcp(int[] s, int[] sa) {
        int n = sa.length;
        int[] rank = new int[n];
        for (int i = 0; i < n; i++) rank[sa[i]] = i;
        int[] lcp = new int[Math.max(0, n - 1)];
        for (int i = 0, k = 0; i < n; i++) {
            if (rank[i] == n - 1) {
                k = 0;
                continue;
            }
            int j = sa[rank[i] + 1];
            while (i + k < n && j + k < n && s[i + k] == s[j + k]) k++;
            lcp[rank[i]] = k;
            if (k > 0) k--;
        }
        return lcp;
    }

    public static int[] lcp(String s, int[] sa) {
        return lcp(s.chars().toArray(), sa);
    }

    /** Number of distinct non-empty substrings: n(n + 1)/2 − Σ lcp. */
    public static long countDistinctSubstrings(String s) {
        long n = s.length();
        long total = n * (n + 1) / 2;
        for (int x : lcp(s, build(s))) total -= x;
        return total;
    }

    /** The k-th (1-based) distinct substring in lexicographic order; empty if k is too large. */
    public static String kthDistinctSubstring(String s, long k) {
        int[] sa = build(s);
        int[] lcp = lcp(s, sa);
        for (int i = 0; i < s.length(); i++) {
            int shared = i == 0 ? 0 : lcp[i - 1];
            long fresh = s.length() - sa[i] - shared;
            if (k <= fresh) return s.substring(sa[i], sa[i] + shared + (int) k);
            k -= fresh;
        }
        return "";
    }

    /** Number of occurrences of pattern in s: two binary searches over the suffix array. */
    public static int countOccurrences(String s, int[] sa, String pattern) {
        return first(s, sa, pattern, false) - first(s, sa, pattern, true);
    }

    private static int first(String s, int[] sa, String pattern, boolean strict) {
        int low = 0;
        int high = sa.length;
        while (low < high) {
            int mid = (low + high) / 2;
            String prefix = s.substring(sa[mid], Math.min(s.length(), sa[mid] + pattern.length()));
            int c = Integer.signum(prefix.compareTo(pattern));
            if (c < 0 || (!strict && c == 0)) low = mid + 1;
            else high = mid;
        }
        return low;
    }

    /** Length of the longest common substring of a and b, via the suffix array of a + separator + b. */
    public static int longestCommonSubstring(String a, String b) {
        int[] joined = new int[a.length() + b.length() + 1];
        for (int i = 0; i < a.length(); i++) joined[i] = a.charAt(i);
        joined[a.length()] = -1;
        for (int i = 0; i < b.length(); i++) joined[a.length() + 1 + i] = b.charAt(i);
        int[] sa = build(joined);
        int[] lcp = lcp(joined, sa);
        int best = 0;
        for (int i = 0; i + 1 < sa.length; i++) {
            if ((sa[i] < a.length()) != (sa[i + 1] < a.length())) best = Math.max(best, lcp[i]);
        }
        return best;
    }
}
