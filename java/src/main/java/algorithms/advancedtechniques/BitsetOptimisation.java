package algorithms.advancedtechniques;

import java.util.ArrayDeque;
import java.util.ArrayList;
import java.util.List;

public final class BitsetOptimisation {

    /** A fixed-size bitset whose size is chosen at run time: 64 booleans per machine word. */
    public static final class DynamicBitset {
        private final int bits;
        private final long[] words;

        public DynamicBitset(int bits) {
            this.bits = bits;
            words = new long[(bits + 63) / 64];
        }

        public int size() {
            return bits;
        }

        public boolean test(int i) {
            return ((words[i >> 6] >>> (i & 63)) & 1L) != 0;
        }

        public void set(int i) {
            words[i >> 6] |= 1L << (i & 63);
        }

        public int count() {
            int total = 0;
            for (long w : words) total += Long.bitCount(w);
            return total;
        }

        public void orWith(DynamicBitset other) {
            for (int i = 0; i < words.length; i++) words[i] |= other.words[i];
        }

        /** popcount(this AND other). */
        public int andCount(DynamicBitset other) {
            int total = 0;
            for (int i = 0; i < words.length; i++) total += Long.bitCount(words[i] & other.words[i]);
            return total;
        }

        /** this |= this &lt;&lt; shift (bits beyond size dropped): the subset-sum step. */
        public void orShiftLeft(int shift) {
            if (shift <= 0) return;
            int wordShift = shift >> 6;
            int bitShift = shift & 63;
            for (int i = words.length - 1; i >= wordShift; i--) {
                long moved = words[i - wordShift] << bitShift;
                if (bitShift != 0 && i - wordShift - 1 >= 0) moved |= words[i - wordShift - 1] >>> (64 - bitShift);
                words[i] |= moved;
            }
            if (bits % 64 != 0 && words.length > 0) words[words.length - 1] &= (1L << (bits % 64)) - 1;
        }
    }

    private BitsetOptimisation() {
    }

    /** Which sums 0 .. limit can be formed from a subset of the weights? O(n · limit / 64). */
    public static DynamicBitset subsetSums(int[] weights, int limit) {
        DynamicBitset reachable = new DynamicBitset(limit + 1);
        reachable.set(0);
        for (int w : weights) reachable.orShiftLeft(w);
        return reachable;
    }

    /** For every vertex of a DAG, how many vertices it reaches (itself included), O(n · m / 64); edges[i] = {u, v}. */
    public static int[] reachableCounts(int n, int[][] edges) {
        List<List<Integer>> out = new ArrayList<>();
        for (int v = 0; v < n; v++) out.add(new ArrayList<>());
        int[] indegree = new int[n];
        for (int[] e : edges) {
            out.get(e[0]).add(e[1]);
            indegree[e[1]]++;
        }
        List<Integer> order = new ArrayList<>();
        ArrayDeque<Integer> queue = new ArrayDeque<>();
        for (int v = 0; v < n; v++) {
            if (indegree[v] == 0) queue.add(v);
        }
        while (!queue.isEmpty()) {
            int v = queue.poll();
            order.add(v);
            for (int u : out.get(v)) {
                if (--indegree[u] == 0) queue.add(u);
            }
        }
        DynamicBitset[] reach = new DynamicBitset[n];
        int[] counts = new int[n];
        for (int i = order.size() - 1; i >= 0; i--) {
            int v = order.get(i);
            reach[v] = new DynamicBitset(n);
            reach[v].set(v);
            for (int u : out.get(v)) reach[v].orWith(reach[u]);
            counts[v] = reach[v].count();
        }
        return counts;
    }

    /** Triangles in a simple undirected graph: Σ over edges of |N(u) ∩ N(v)|, divided by 3. */
    public static long countTriangles(int n, int[][] edges) {
        DynamicBitset[] adjacent = new DynamicBitset[n];
        for (int v = 0; v < n; v++) adjacent[v] = new DynamicBitset(n);
        for (int[] e : edges) {
            adjacent[e[0]].set(e[1]);
            adjacent[e[1]].set(e[0]);
        }
        long total = 0;
        for (int[] e : edges) total += adjacent[e[0]].andCount(adjacent[e[1]]);
        return total / 3;
    }
}
