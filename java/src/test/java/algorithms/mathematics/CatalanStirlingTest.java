package algorithms.mathematics;

import static org.junit.jupiter.api.Assertions.assertEquals;

import org.junit.jupiter.api.Test;

class CatalanStirlingTest {

    private static final long MOD = 1_000_000_007L;

    @Test
    void catalanCountsBalancedBrackets() {
        long[] catalan = CatalanStirling.catalan(30, MOD);
        long[] known = {1, 1, 2, 5, 14, 42, 132, 429, 1430, 4862, 16796};
        for (int i = 0; i < known.length; i++) assertEquals(known[i], catalan[i]);
        for (int n = 0; n <= 10; n++) {
            long count = 0;
            for (int mask = 0; mask < 1 << (2 * n); mask++) {
                int depth = 0;
                boolean ok = true;
                for (int i = 0; i < 2 * n && ok; i++) {
                    depth += (mask >> i & 1) == 1 ? 1 : -1;
                    ok = depth >= 0;
                }
                if (ok && depth == 0) count++;
            }
            assertEquals(count, catalan[n]);
        }
        for (int n = 1; n < catalan.length; n++) {
            long sum = 0;
            for (int i = 0; i < n; i++) sum = (sum + catalan[i] * catalan[n - 1 - i]) % MOD;
            assertEquals(sum, catalan[n]);
        }
    }

    @Test
    void stirlingAndBellMatchEnumeration() {
        long[][] s2 = CatalanStirling.stirlingSecondKind(12, MOD);
        long[][] s1 = CatalanStirling.stirlingFirstKind(12, MOD);
        long[] bell = CatalanStirling.bell(12, MOD);
        assertEquals(7, s2[4][2]);
        assertEquals(11, s1[4][2]);
        assertEquals(52, bell[5]);
        for (int n = 1; n <= 8; n++) {
            long[] partitions = new long[n + 1];
            assign(0, 0, n, partitions);
            long total = 0;
            for (int k = 0; k <= n; k++) {
                assertEquals(partitions[k], s2[n][k]);
                total += partitions[k];
            }
            assertEquals(total, bell[n]);
            long[] byCycles = new long[n + 1];
            permute(new int[n], new boolean[n], 0, byCycles);
            for (int k = 0; k <= n; k++) assertEquals(byCycles[k], s1[n][k]);
        }
    }

    private static void assign(int i, int used, int n, long[] partitions) {
        if (i == n) {
            partitions[used]++;
            return;
        }
        for (int b = 0; b <= used && b < n; b++) assign(i + 1, b == used ? used + 1 : used, n, partitions);
    }

    private static void permute(int[] p, boolean[] used, int position, long[] byCycles) {
        int n = p.length;
        if (position == n) {
            boolean[] seen = new boolean[n];
            int cycles = 0;
            for (int i = 0; i < n; i++) {
                if (seen[i]) continue;
                cycles++;
                for (int j = i; !seen[j]; j = p[j]) seen[j] = true;
            }
            byCycles[cycles]++;
            return;
        }
        for (int v = 0; v < n; v++) {
            if (used[v]) continue;
            used[v] = true;
            p[position] = v;
            permute(p, used, position + 1, byCycles);
            used[v] = false;
        }
    }
}
