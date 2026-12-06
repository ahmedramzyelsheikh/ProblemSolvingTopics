package algorithms.advancedtechniques;

import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;

public final class ParallelBinarySearch {

    private ParallelBinarySearch() {
    }

    /**
     * Meteors-style parallel binary search: owner[p] owns position p, updates[t] = {l, r, x} adds x to [l, r], need[i] is
     * member i's target. Returns the smallest number of updates after which each member reaches its target, or −1.
     */
    public static int[] earliestCompletion(int m, int[] owner, long[][] updates, long[] need) {
        int q = need.length;
        int k = updates.length;
        List<List<Integer>> positions = new ArrayList<>();
        for (int i = 0; i < q; i++) positions.add(new ArrayList<>());
        for (int p = 0; p < m; p++) positions.get(owner[p]).add(p);
        int[] low = new int[q];
        int[] high = new int[q];
        Arrays.fill(low, 1);
        Arrays.fill(high, k + 1);
        long[] tree = new long[m + 1];
        while (true) {
            List<List<Integer>> at = new ArrayList<>();
            for (int t = 0; t <= k + 1; t++) at.add(new ArrayList<>());
            boolean active = false;
            for (int i = 0; i < q; i++) {
                if (low[i] >= high[i]) continue;
                at.get((low[i] + high[i]) / 2).add(i);
                active = true;
            }
            if (!active) break;
            Arrays.fill(tree, 0);
            for (int t = 1; t <= k; t++) {
                long[] u = updates[t - 1];
                for (int i = (int) u[0] + 1; i <= m; i += i & -i) tree[i] += u[2];
                for (int i = (int) u[1] + 2; i <= m; i += i & -i) tree[i] -= u[2];
                for (int i : at.get(t)) {
                    long total = 0;
                    for (int p : positions.get(i)) {
                        for (int j = p + 1; j > 0; j -= j & -j) total += tree[j];
                        if (total >= need[i]) break;
                    }
                    if (total >= need[i]) high[i] = t;
                    else low[i] = t + 1;
                }
            }
        }
        int[] answer = new int[q];
        for (int i = 0; i < q; i++) answer[i] = low[i] == k + 1 ? -1 : low[i];
        return answer;
    }
}
