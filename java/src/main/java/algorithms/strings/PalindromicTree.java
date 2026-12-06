package algorithms.strings;

import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;

/**
 * Palindromic tree (eertree): one node per distinct palindrome of the string read so far. Node 0 is the imaginary
 * root of length −1, node 1 the empty palindrome; every other node is a palindrome.
 */
public final class PalindromicTree {

    private final int alphabet;
    private final char first;
    private final List<Integer> text = new ArrayList<>();
    private final List<Integer> len = new ArrayList<>();
    private final List<Integer> link = new ArrayList<>();
    private final List<Integer> firstEnd = new ArrayList<>();
    private final List<Long> count = new ArrayList<>();
    private final List<Integer> depth = new ArrayList<>();
    private final List<int[]> next = new ArrayList<>();
    private final List<Integer> longestSuffix = new ArrayList<>();
    private final List<Integer> suffixCount = new ArrayList<>();
    private int last = 1;

    public PalindromicTree(int alphabet, char first) {
        this.alphabet = alphabet;
        this.first = first;
        newNode(-1, 0, -1);
        newNode(0, 0, -1);
    }

    public PalindromicTree() {
        this(26, 'a');
    }

    /** Appends ch; returns true if a new distinct palindrome appeared. */
    public boolean add(char ch) {
        int c = ch - first;
        int position = text.size();
        text.add(c);
        int parent = extendable(last, position, c);
        boolean created = false;
        if (next.get(parent)[c] < 0) {
            int length = len.get(parent) + 2;
            int suffixLink = length == 1 ? 1 : next.get(extendable(link.get(parent), position, c))[c];
            int node = newNode(length, suffixLink, position);
            depth.set(node, depth.get(suffixLink) + 1);
            next.get(parent)[c] = node;
            created = true;
        }
        last = next.get(parent)[c];
        count.set(last, count.get(last) + 1);
        longestSuffix.add(len.get(last));
        suffixCount.add(depth.get(last));
        return created;
    }

    public int size() {
        return len.size();
    }

    public int distinctPalindromes() {
        return size() - 2;
    }

    public int len(int node) {
        return len.get(node);
    }

    public int link(int node) {
        return link.get(node);
    }

    public int last() {
        return last;
    }

    /** The palindrome of a node (nodes 2 .. size − 1). */
    public String palindrome(int node) {
        StringBuilder builder = new StringBuilder();
        for (int i = firstEnd.get(node) - len.get(node) + 1; i <= firstEnd.get(node); i++) builder.append((char) (first + text.get(i)));
        return builder.toString();
    }

    /** occurrences[node] = how many times the node's palindrome occurs in the whole string. */
    public long[] occurrences() {
        long[] total = new long[size()];
        for (int node = 0; node < size(); node++) total[node] = count.get(node);
        for (int node = size() - 1; node >= 2; node--) total[link.get(node)] += total[node];
        return total;
    }

    /** For every position i: the length of the longest palindrome ending at i. */
    public int[] longestSuffixPalindromes() {
        return longestSuffix.stream().mapToInt(Integer::intValue).toArray();
    }

    /** For every position i: the number of palindromes ending at i. */
    public int[] palindromesEndingAt() {
        return suffixCount.stream().mapToInt(Integer::intValue).toArray();
    }

    private int newNode(int length, int suffixLink, int end) {
        len.add(length);
        link.add(suffixLink);
        firstEnd.add(end);
        count.add(0L);
        depth.add(0);
        int[] row = new int[alphabet];
        Arrays.fill(row, -1);
        next.add(row);
        return len.size() - 1;
    }

    private int extendable(int v, int position, int c) {
        while (true) {
            int before = position - 1 - len.get(v);
            if (before >= 0 && text.get(before) == c) return v;
            v = link.get(v);
        }
    }
}
