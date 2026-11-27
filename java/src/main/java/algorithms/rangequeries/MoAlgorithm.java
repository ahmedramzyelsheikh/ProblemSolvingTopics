package algorithms.rangequeries;

import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;

public final class MoAlgorithm {

    public record Operation(boolean update, int first, int second) {
    }

    private MoAlgorithm() {
    }

    public static Integer[] order(int[][] queries, int block) {
        Integer[] order = new Integer[queries.length];
        for (int i = 0; i < order.length; i++) order[i] = i;
        Arrays.sort(order, (a, b) -> {
            int ba = queries[a][0] / block;
            int bb = queries[b][0] / block;
            if (ba != bb) return Integer.compare(ba, bb);
            return (ba & 1) == 1 ? Integer.compare(queries[b][1], queries[a][1]) : Integer.compare(queries[a][1], queries[b][1]);
        });
        return order;
    }

    public static int[] distinctInRanges(int[] values, int[][] queries) {
        int n = values.length;
        for (int[] q : queries) if (q[0] < 0 || q[1] > n || q[0] > q[1]) throw new IndexOutOfBoundsException("invalid range");
        int[] sorted = Arrays.stream(values).distinct().sorted().toArray();
        int[] ids = new int[n];
        for (int i = 0; i < n; i++) ids[i] = Arrays.binarySearch(sorted, values[i]);
        int block = Math.max(1, (int) (n / Math.max(1.0, Math.sqrt(queries.length))));
        int[] count = new int[sorted.length];
        int[] answer = new int[queries.length];
        int distinct = 0;
        int curL = 0;
        int curR = 0;
        for (int q : order(queries, block)) {
            int l = queries[q][0];
            int r = queries[q][1];
            while (curR < r) if (count[ids[curR++]]++ == 0) distinct++;
            while (curL > l) if (count[ids[--curL]]++ == 0) distinct++;
            while (curR > r) if (--count[ids[--curR]] == 0) distinct--;
            while (curL < l) if (--count[ids[curL++]] == 0) distinct--;
            answer[q] = distinct;
        }
        return answer;
    }

    public static List<Integer> distinctWithUpdates(int[] initial, List<Operation> operations) {
        int n = initial.length;
        List<Integer> all = new ArrayList<>();
        for (int v : initial) all.add(v);
        for (Operation op : operations) {
            if (op.update()) {
                if (op.first() < 0 || op.first() >= n) throw new IndexOutOfBoundsException("update position out of range");
                all.add(op.second());
            } else if (op.first() < 0 || op.second() > n || op.first() > op.second()) {
                throw new IndexOutOfBoundsException("invalid range");
            }
        }
        int[] sorted = all.stream().mapToInt(Integer::intValue).distinct().sorted().toArray();
        int[] values = new int[n];
        for (int i = 0; i < n; i++) values[i] = Arrays.binarySearch(sorted, initial[i]);
        int[] current = values.clone();
        List<int[]> updates = new ArrayList<>();
        List<int[]> queries = new ArrayList<>();
        for (Operation op : operations) {
            if (op.update()) {
                int after = Arrays.binarySearch(sorted, op.second());
                updates.add(new int[] {op.first(), current[op.first()], after});
                current[op.first()] = after;
            } else {
                queries.add(new int[] {op.first(), op.second(), updates.size(), queries.size()});
            }
        }
        int block = Math.max(1, (int) Math.cbrt((double) n * n));
        queries.sort((a, b) -> {
            if (a[0] / block != b[0] / block) return Integer.compare(a[0] / block, b[0] / block);
            if (a[1] / block != b[1] / block) return Integer.compare(a[1] / block, b[1] / block);
            return Integer.compare(a[2], b[2]);
        });
        int[] count = new int[sorted.length];
        int[] answer = new int[queries.size()];
        int[] state = {0, 0, 0};
        int time = 0;
        for (int[] q : queries) {
            while (time < q[2]) {
                apply(values, count, state, updates.get(time)[0], updates.get(time)[2]);
                time++;
            }
            while (time > q[2]) {
                time--;
                apply(values, count, state, updates.get(time)[0], updates.get(time)[1]);
            }
            while (state[2] < q[1]) if (count[values[state[2]++]]++ == 0) state[0]++;
            while (state[1] > q[0]) if (count[values[--state[1]]]++ == 0) state[0]++;
            while (state[2] > q[1]) if (--count[values[--state[2]]] == 0) state[0]--;
            while (state[1] < q[0]) if (--count[values[state[1]++]] == 0) state[0]--;
            answer[q[3]] = state[0];
        }
        List<Integer> result = new ArrayList<>();
        for (int a : answer) result.add(a);
        return result;
    }

    private static void apply(int[] values, int[] count, int[] state, int position, int value) {
        if (state[1] <= position && position < state[2]) {
            if (--count[values[position]] == 0) state[0]--;
            if (count[value]++ == 0) state[0]++;
        }
        values[position] = value;
    }
}
