package algorithms.rangequeries;

import algorithms.trees.TreeTraversal;
import java.util.Arrays;
import java.util.List;

public final class MergeableSegmentTrees {

    public record Mode(int value, long count) {
    }

    private final int universe;
    private long[] total = new long[16];
    private long[] bestCount = new long[16];
    private int[] bestValue = new int[16];
    private int[] left = new int[16];
    private int[] right = new int[16];
    private int count = 1;

    public MergeableSegmentTrees(int universe) {
        if (universe < 1) throw new IllegalArgumentException("universe must be positive");
        this.universe = universe;
    }

    public int nodeCount() {
        return count;
    }

    public int make(int value) {
        return insert(0, value, 1);
    }

    public int insert(int root, int value) {
        return insert(root, value, 1);
    }

    public int insert(int root, int value, long copies) {
        if (value < 0 || value >= universe) throw new IndexOutOfBoundsException("value outside the universe");
        return insert(root, 0, universe, value, copies);
    }

    public int merge(int a, int b) {
        return merge(a, b, 0, universe);
    }

    public long count(int root, int low, int high) {
        return count(root, 0, universe, low, high);
    }

    public long total(int root) {
        return total[root];
    }

    public Mode mode(int root) {
        if (root == 0) throw new IllegalStateException("empty set");
        return new Mode(bestValue[root], bestCount[root]);
    }

    public static Mode[] subtreeModes(List<List<Integer>> adjacency, int[] colours, int root) {
        TreeTraversal.RootedTree tree = TreeTraversal.rootTree(adjacency, root);
        int largest = 0;
        for (int c : colours) largest = Math.max(largest, c);
        MergeableSegmentTrees forest = new MergeableSegmentTrees(largest + 1);
        int n = adjacency.size();
        int[] handle = new int[n];
        Mode[] answer = new Mode[n];
        for (int i = n - 1; i >= 0; i--) {
            int v = tree.preorder()[i];
            handle[v] = forest.insert(handle[v], colours[v]);
            answer[v] = forest.mode(handle[v]);
            int parent = tree.parent()[v];
            if (parent >= 0) handle[parent] = forest.merge(handle[parent], handle[v]);
        }
        return answer;
    }

    private int create(int lo) {
        if (count == total.length) {
            total = Arrays.copyOf(total, 2 * count);
            bestCount = Arrays.copyOf(bestCount, 2 * count);
            bestValue = Arrays.copyOf(bestValue, 2 * count);
            left = Arrays.copyOf(left, 2 * count);
            right = Arrays.copyOf(right, 2 * count);
        }
        total[count] = 0;
        bestCount[count] = 0;
        bestValue[count] = lo;
        left[count] = 0;
        right[count] = 0;
        return count++;
    }

    private void pull(int v) {
        int l = left[v];
        int r = right[v];
        total[v] = total[l] + total[r];
        if (l != 0 && (r == 0 || bestCount[l] >= bestCount[r])) {
            bestCount[v] = bestCount[l];
            bestValue[v] = bestValue[l];
        } else {
            bestCount[v] = bestCount[r];
            bestValue[v] = bestValue[r];
        }
    }

    private int insert(int node, int lo, int hi, int value, long copies) {
        if (node == 0) node = create(lo);
        if (hi - lo == 1) {
            total[node] += copies;
            bestCount[node] = total[node];
            bestValue[node] = lo;
            return node;
        }
        int mid = (lo + hi) / 2;
        if (value < mid) {
            int child = insert(left[node], lo, mid, value, copies);
            left[node] = child;
        } else {
            int child = insert(right[node], mid, hi, value, copies);
            right[node] = child;
        }
        pull(node);
        return node;
    }

    private int merge(int a, int b, int lo, int hi) {
        if (a == 0) return b;
        if (b == 0) return a;
        if (hi - lo == 1) {
            total[a] += total[b];
            bestCount[a] = total[a];
            return a;
        }
        int mid = (lo + hi) / 2;
        int l = merge(left[a], left[b], lo, mid);
        int r = merge(right[a], right[b], mid, hi);
        left[a] = l;
        right[a] = r;
        pull(a);
        return a;
    }

    private long count(int node, int lo, int hi, int low, int high) {
        if (node == 0 || high <= lo || hi <= low) return 0;
        if (low <= lo && hi <= high) return total[node];
        int mid = (lo + hi) / 2;
        return count(left[node], lo, mid, low, high) + count(right[node], mid, hi, low, high);
    }
}
