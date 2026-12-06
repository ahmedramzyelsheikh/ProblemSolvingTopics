package algorithms.strings;

import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;

/**
 * Aho–Corasick automaton over the letters first .. first + alphabet − 1. Add every pattern, then build(); after that
 * go is a full transition function.
 */
public final class AhoCorasick {

    private final int alphabet;
    private final char first;
    private final List<int[]> next = new ArrayList<>();
    private final List<Integer> link = new ArrayList<>();
    private final List<Integer> dictionary = new ArrayList<>();
    private final List<Integer> depth = new ArrayList<>();
    private final List<Long> matches = new ArrayList<>();
    private final List<List<Integer>> ends = new ArrayList<>();
    private final List<Integer> nodeOf = new ArrayList<>();
    private final List<Integer> order = new ArrayList<>();

    public AhoCorasick(int alphabet, char first) {
        this.alphabet = alphabet;
        this.first = first;
        newNode();
    }

    public AhoCorasick() {
        this(26, 'a');
    }

    public int size() {
        return next.size();
    }

    public int add(String pattern) {
        int v = 0;
        for (int i = 0; i < pattern.length(); i++) {
            int c = pattern.charAt(i) - first;
            if (next.get(v)[c] == -1) {
                int created = newNode();
                next.get(v)[c] = created;
                depth.set(created, depth.get(v) + 1);
            }
            v = next.get(v)[c];
        }
        ends.get(v).add(nodeOf.size());
        nodeOf.add(v);
        return nodeOf.size() - 1;
    }

    /** Suffix links, dictionary links and the completed transitions, in BFS order. */
    public void build() {
        order.clear();
        order.add(0);
        for (int head = 0; head < order.size(); head++) {
            int v = order.get(head);
            int l = link.get(v);
            matches.set(v, ends.get(v).size() + (v == 0 ? 0 : matches.get(l)));
            dictionary.set(v, v == 0 ? -1 : (ends.get(l).isEmpty() ? dictionary.get(l) : l));
            int[] row = next.get(v);
            for (int c = 0; c < alphabet; c++) {
                int u = row[c];
                if (u == -1) {
                    row[c] = v == 0 ? 0 : next.get(l)[c];
                } else {
                    link.set(u, v == 0 ? 0 : next.get(l)[c]);
                    order.add(u);
                }
            }
        }
    }

    public int go(int state, char ch) {
        return next.get(state)[ch - first];
    }

    public int link(int state) {
        return link.get(state);
    }

    /** Number of patterns (with multiplicity) that are suffixes of the state's string. */
    public long matches(int state) {
        return matches.get(state);
    }

    /** occurrences[id] = number of occurrences of pattern id in text. */
    public long[] countOccurrences(String text) {
        long[] visits = new long[next.size()];
        int v = 0;
        for (int i = 0; i < text.length(); i++) {
            v = go(v, text.charAt(i));
            visits[v]++;
        }
        for (int i = order.size() - 1; i >= 1; i--) visits[link.get(order.get(i))] += visits[order.get(i)];
        long[] occurrences = new long[nodeOf.size()];
        for (int id = 0; id < nodeOf.size(); id++) occurrences[id] = visits[nodeOf.get(id)];
        return occurrences;
    }

    /** Every occurrence as {start position, pattern id}, in order of the end position. */
    public List<int[]> findAll(String text) {
        List<int[]> found = new ArrayList<>();
        int v = 0;
        for (int i = 0; i < text.length(); i++) {
            v = go(v, text.charAt(i));
            for (int u = ends.get(v).isEmpty() ? dictionary.get(v) : v; u > 0; u = dictionary.get(u)) {
                for (int id : ends.get(u)) found.add(new int[] {i - depth.get(u) + 1, id});
            }
        }
        return found;
    }

    private int newNode() {
        int[] row = new int[alphabet];
        Arrays.fill(row, -1);
        next.add(row);
        link.add(0);
        dictionary.add(-1);
        depth.add(0);
        matches.add(0L);
        ends.add(new ArrayList<>());
        return next.size() - 1;
    }
}
