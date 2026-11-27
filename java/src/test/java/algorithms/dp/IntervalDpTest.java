package algorithms.dp;

import static org.junit.jupiter.api.Assertions.assertEquals;

import java.util.ArrayList;
import java.util.List;
import java.util.Random;
import org.junit.jupiter.api.Test;

class IntervalDpTest {

    private static long mergeBrute(List<Long> piles) {
        if (piles.size() <= 1) return 0;
        long best = Long.MAX_VALUE;
        for (int i = 0; i + 1 < piles.size(); i++) {
            List<Long> next = new ArrayList<>(piles);
            next.set(i, next.get(i) + next.get(i + 1));
            next.remove(i + 1);
            best = Math.min(best, piles.get(i) + piles.get(i + 1) + mergeBrute(next));
        }
        return best;
    }

    private static long diff(long[] a, int l, int r) {
        if (l > r) return 0;
        return Math.max(a[l] - diff(a, l + 1, r), a[r] - diff(a, l, r - 1));
    }

    private static long chain(long[] dims, int i, int j) {
        if (i == j) return 0;
        long best = Long.MAX_VALUE;
        for (int k = i; k < j; k++) best = Math.min(best, chain(dims, i, k) + chain(dims, k + 1, j) + dims[i] * dims[k + 1] * dims[j + 1]);
        return best;
    }

    @Test
    void intervalResultsMatchBruteForce() {
        assertEquals(new IntervalDp.ChainOrder(4500, "((A1A2)A3)"), IntervalDp.matrixChain(new long[] {10, 30, 5, 60}));
        assertEquals(18, IntervalDp.mergePiles(new long[] {4, 1, 1, 4}));
        assertEquals(8, IntervalDp.removalGame(new long[] {4, 5, 1, 3}));
        Random random = new Random(906);
        for (int iteration = 0; iteration < 200; iteration++) {
            int n = 1 + random.nextInt(7);
            long[] a = new long[n];
            List<Long> list = new ArrayList<>();
            long total = 0;
            for (int i = 0; i < n; i++) {
                a[i] = 1 + random.nextInt(9);
                list.add(a[i]);
                total += a[i];
            }
            assertEquals(mergeBrute(list), IntervalDp.mergePiles(a));
            assertEquals((total + diff(a, 0, n - 1)) / 2, IntervalDp.removalGame(a));
            long[] dims = new long[n + 1];
            for (int i = 0; i <= n; i++) dims[i] = 1 + random.nextInt(9);
            IntervalDp.ChainOrder got = IntervalDp.matrixChain(dims);
            assertEquals(chain(dims, 0, n - 1), got.cost());
            assertEquals(n, got.order().chars().filter(ch -> ch == 'A').count());
        }
    }
}
