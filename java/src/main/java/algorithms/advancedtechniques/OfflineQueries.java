package algorithms.advancedtechniques;

import java.util.Arrays;
import java.util.Comparator;
import java.util.HashMap;
import java.util.Map;
import java.util.stream.IntStream;

public final class OfflineQueries {

    private OfflineQueries() {
    }

    /**
     * Distinct values in a[l..r] (inclusive) for every query {l, r}, offline in O((n + q) log n): sweep the right end; a
     * Fenwick tree marks only the last occurrence of every value seen so far.
     */
    public static int[] distinctInRanges(int[] a, int[][] queries) {
        int[] tree = new int[a.length + 1];
        Map<Integer, Integer> last = new HashMap<>();
        int[] answer = new int[queries.length];
        Integer[] order = IntStream.range(0, queries.length).boxed().sorted(Comparator.comparingInt(q -> queries[q][1])).toArray(Integer[]::new);
        int right = -1;
        for (int id : order) {
            int l = queries[id][0];
            int r = queries[id][1];
            while (right < r) {
                right++;
                Integer previous = last.get(a[right]);
                if (previous != null) add(tree, previous, -1);
                add(tree, right, 1);
                last.put(a[right], right);
            }
            answer[id] = prefix(tree, r + 1) - prefix(tree, l);
        }
        return answer;
    }

    private static void add(int[] tree, int i, int delta) {
        for (i++; i < tree.length; i += i & -i) tree[i] += delta;
    }

    private static int prefix(int[] tree, int i) {
        int s = 0;
        for (; i > 0; i -= i & -i) s += tree[i];
        return s;
    }

    /** For every query {u, v, limit}: are u and v connected by edges {u, v, w} with w ≤ limit? Offline with a DSU. */
    public static boolean[] thresholdConnectivity(int n, long[][] edges, long[][] queries) {
        long[][] sorted = edges.clone();
        Arrays.sort(sorted, Comparator.comparingLong(e -> e[2]));
        int[] parent = IntStream.range(0, n).toArray();
        Integer[] order = IntStream.range(0, queries.length).boxed().sorted(Comparator.comparingLong(q -> queries[q][2])).toArray(Integer[]::new);
        boolean[] answer = new boolean[queries.length];
        int next = 0;
        for (int id : order) {
            for (; next < sorted.length && sorted[next][2] <= queries[id][2]; next++) {
                parent[find(parent, (int) sorted[next][0])] = find(parent, (int) sorted[next][1]);
            }
            answer[id] = find(parent, (int) queries[id][0]) == find(parent, (int) queries[id][1]);
        }
        return answer;
    }

    private static int find(int[] parent, int v) {
        while (parent[v] != v) v = parent[v] = parent[parent[v]];
        return v;
    }
}
