package algorithms.strings;

import java.util.ArrayList;
import java.util.Arrays;
import java.util.Comparator;
import java.util.List;
import java.util.stream.IntStream;

/**
 * The minimal DFA that accepts exactly the substrings of s, over the letters first .. first + alphabet − 1. Every
 * state is a class of substrings with the same set of end positions; state 0 is the empty string.
 */
public final class SuffixAutomaton {

    private final int alphabet;
    private final char first;
    private final List<Integer> len = new ArrayList<>();
    private final List<Integer> link = new ArrayList<>();
    private final List<Long> occurrences = new ArrayList<>();
    private final List<Integer> firstEnd = new ArrayList<>();
    private final List<int[]> next = new ArrayList<>();
    private int last;

    public SuffixAutomaton(String s, int alphabet, char first) {
        this.alphabet = alphabet;
        this.first = first;
        newState(0, -1, 0, -1);
        for (int i = 0; i < s.length(); i++) extend(s.charAt(i) - first);
        int[] order = IntStream.range(0, size()).boxed().sorted(Comparator.comparingInt((Integer v) -> len.get(v)).reversed())
                .mapToInt(Integer::intValue).toArray();
        for (int v : order) {
            int l = link.get(v);
            if (l >= 0) occurrences.set(l, occurrences.get(l) + occurrences.get(v));
        }
    }

    public SuffixAutomaton(String s) {
        this(s, 26, 'a');
    }

    public int size() {
        return len.size();
    }

    public int len(int state) {
        return len.get(state);
    }

    public int link(int state) {
        return link.get(state);
    }

    public int go(int state, char ch) {
        return next.get(state)[ch - first];
    }

    /** The state reached by reading pattern, or −1 if pattern is not a substring. */
    public int find(String pattern) {
        int v = 0;
        for (int i = 0; i < pattern.length(); i++) {
            v = next.get(v)[pattern.charAt(i) - first];
            if (v < 0) return -1;
        }
        return v;
    }

    public boolean contains(String pattern) {
        return find(pattern) >= 0;
    }

    public long countOccurrences(String pattern) {
        if (pattern.isEmpty()) return len.get(last) + 1L;
        int v = find(pattern);
        return v < 0 ? 0 : occurrences.get(v);
    }

    /** Start of the first occurrence of pattern, or −1. */
    public int firstOccurrence(String pattern) {
        int v = find(pattern);
        return v < 0 ? -1 : firstEnd.get(v) - pattern.length() + 1;
    }

    public long countDistinctSubstrings() {
        long total = 0;
        for (int v = 1; v < size(); v++) total += len.get(v) - len.get(link.get(v));
        return total;
    }

    /** Length of the longest substring of t that is also a substring of s. */
    public int longestCommonSubstring(String t) {
        int v = 0;
        int length = 0;
        int best = 0;
        for (int i = 0; i < t.length(); i++) {
            int c = t.charAt(i) - first;
            while (v > 0 && next.get(v)[c] < 0) {
                v = link.get(v);
                length = len.get(v);
            }
            if (next.get(v)[c] >= 0) {
                v = next.get(v)[c];
                length++;
            }
            best = Math.max(best, length);
        }
        return best;
    }

    private int newState(int length, int suffixLink, long count, int end) {
        len.add(length);
        link.add(suffixLink);
        occurrences.add(count);
        firstEnd.add(end);
        int[] row = new int[alphabet];
        Arrays.fill(row, -1);
        next.add(row);
        return len.size() - 1;
    }

    private void extend(int c) {
        int current = newState(len.get(last) + 1, 0, 1, len.get(last));
        int p = last;
        while (p >= 0 && next.get(p)[c] < 0) {
            next.get(p)[c] = current;
            p = link.get(p);
        }
        if (p >= 0) {
            int q = next.get(p)[c];
            if (len.get(p) + 1 == len.get(q)) {
                link.set(current, q);
            } else {
                int clone = newState(len.get(p) + 1, link.get(q), 0, firstEnd.get(q));
                next.set(clone, next.get(q).clone());
                while (p >= 0 && next.get(p)[c] == q) {
                    next.get(p)[c] = clone;
                    p = link.get(p);
                }
                link.set(q, clone);
                link.set(current, clone);
            }
        }
        last = current;
    }
}
