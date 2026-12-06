package algorithms.advancedtechniques;

import java.util.ArrayList;
import java.util.Arrays;
import java.util.Comparator;
import java.util.List;
import java.util.stream.IntStream;

/** 3D dominance counting by CDQ divide and conquer, O(n log² n). */
public final class Cdq {

    private static final class Group {
        final long a;
        final long b;
        final long c;
        long weight;
        long below;

        Group(long a, long b, long c) {
            this.a = a;
            this.b = b;
            this.c = c;
        }
    }

    private final List<Group> groups = new ArrayList<>();
    private long[] cs;
    private long[] tree;
    private int[] index;
    private int[] buffer;

    private Cdq() {
    }

    /** result[i] = number of j ≠ i with a_j ≤ a_i, b_j ≤ b_i and c_j ≤ c_i; points[i] = {a, b, c}. */
    public static long[] countDominated(long[][] points) {
        int n = points.length;
        long[] result = new long[n];
        if (n == 0) return result;
        Cdq solver = new Cdq();
        Integer[] order = IntStream.range(0, n).boxed().sorted(Comparator.<Integer>comparingLong(i -> points[i][0])
                .thenComparingLong(i -> points[i][1]).thenComparingLong(i -> points[i][2])).toArray(Integer[]::new);
        int[] groupOf = new int[n];
        for (int id : order) {
            long[] p = points[id];
            Group last = solver.groups.isEmpty() ? null : solver.groups.get(solver.groups.size() - 1);
            if (last == null || last.a != p[0] || last.b != p[1] || last.c != p[2]) {
                last = new Group(p[0], p[1], p[2]);
                solver.groups.add(last);
            }
            last.weight++;
            groupOf[id] = solver.groups.size() - 1;
        }
        int g = solver.groups.size();
        solver.cs = solver.groups.stream().mapToLong(x -> x.c).distinct().sorted().toArray();
        solver.tree = new long[solver.cs.length + 1];
        solver.index = IntStream.range(0, g).toArray();
        solver.buffer = new int[g];
        solver.solve(0, g);
        for (int i = 0; i < n; i++) result[i] = solver.groups.get(groupOf[i]).below + solver.groups.get(groupOf[i]).weight - 1;
        return result;
    }

    private int rank(long c) {
        return Arrays.binarySearch(cs, c) + 1;
    }

    private void add(int i, long delta) {
        for (; i < tree.length; i += i & -i) tree[i] += delta;
    }

    private long prefix(int i) {
        long s = 0;
        for (; i > 0; i -= i & -i) s += tree[i];
        return s;
    }

    private void solve(int low, int high) {
        if (high - low <= 1) return;
        int mid = (low + high) / 2;
        solve(low, mid);
        solve(mid, high);
        int left = low;
        for (int right = mid; right < high; right++) {
            Group current = groups.get(index[right]);
            for (; left < mid && groups.get(index[left]).b <= current.b; left++) add(rank(groups.get(index[left]).c), groups.get(index[left]).weight);
            current.below += prefix(rank(current.c));
        }
        for (int i = low; i < left; i++) add(rank(groups.get(index[i]).c), -groups.get(index[i]).weight);
        int x = low;
        int y = mid;
        int k = 0;
        while (x < mid || y < high) {
            buffer[k++] = y >= high || (x < mid && groups.get(index[x]).b <= groups.get(index[y]).b) ? index[x++] : index[y++];
        }
        System.arraycopy(buffer, 0, index, low, high - low);
    }
}
