package algorithms.rangequeries;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertThrows;

import java.util.ArrayList;
import java.util.List;
import java.util.Random;
import org.junit.jupiter.api.Test;

class SparseTableTest {

    @Test
    void idempotentQueriesMatchBruteForce() {
        SparseTable<Long> table = new SparseTable<>(List.of(5L, 2L, 8L, 1L, 9L, 3L), Math::min);
        assertEquals(1L, table.query(0, 6));
        assertEquals(3L, table.query(4, 6));
        assertEquals(8L, table.query(2, 3));
        assertThrows(IndexOutOfBoundsException.class, () -> table.query(3, 3));
        Random random = new Random(701);
        for (int iteration = 0; iteration < 100; iteration++) {
            int n = 1 + random.nextInt(70);
            List<Long> a = new ArrayList<>();
            for (int i = 0; i < n; i++) a.add((long) random.nextInt(1000));
            SparseTable<Long> gcds = new SparseTable<>(a, SparseTableTest::gcd);
            SparseTable<Long> maxes = new SparseTable<>(a, Math::max);
            for (int l = 0; l < n; l++) {
                long g = 0;
                long m = a.get(l);
                for (int r = l + 1; r <= n; r++) {
                    g = gcd(g, a.get(r - 1));
                    m = Math.max(m, a.get(r - 1));
                    assertEquals(g, gcds.query(l, r));
                    assertEquals(m, maxes.query(l, r));
                }
            }
        }
    }

    @Test
    void disjointTableHandlesAnyAssociativeOperation() {
        long mod = 1_000_000_007L;
        Random random = new Random(702);
        for (int iteration = 0; iteration < 100; iteration++) {
            int n = 1 + random.nextInt(70);
            List<Long> a = new ArrayList<>();
            for (int i = 0; i < n; i++) a.add((long) random.nextInt(1000));
            DisjointSparseTable<Long> sums = new DisjointSparseTable<>(a, Long::sum);
            DisjointSparseTable<Long> products = new DisjointSparseTable<>(a, (x, y) -> x * y % mod);
            for (int l = 0; l < n; l++) {
                long s = 0;
                long p = 1;
                for (int r = l + 1; r <= n; r++) {
                    s += a.get(r - 1);
                    p = p * a.get(r - 1) % mod;
                    assertEquals(s, sums.query(l, r));
                    assertEquals(p, products.query(l, r));
                }
            }
        }
    }

    private static long gcd(long a, long b) {
        return b == 0 ? a : gcd(b, a % b);
    }
}
