package algorithms.trees;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertFalse;
import static org.junit.jupiter.api.Assertions.assertTrue;

import java.util.Arrays;
import java.util.Random;
import org.junit.jupiter.api.Test;

class DisjointSetUnionTest {

    @Test
    void matchesLabellingBruteForce() {
        DisjointSetUnion dsu = new DisjointSetUnion(5);
        assertEquals(5, dsu.components());
        assertTrue(dsu.unite(0, 1));
        assertTrue(dsu.unite(3, 4));
        assertFalse(dsu.unite(1, 0));
        assertTrue(dsu.same(3, 4));
        assertFalse(dsu.same(0, 3));
        assertEquals(2, dsu.size(1));
        assertEquals(3, dsu.components());
        Random random = new Random(441);
        for (int iteration = 0; iteration < 100; iteration++) {
            int n = 1 + random.nextInt(60);
            DisjointSetUnion d = new DisjointSetUnion(n);
            int[] label = new int[n];
            for (int i = 0; i < n; i++) label[i] = i;
            for (int step = 0; step < 200; step++) {
                int a = random.nextInt(n);
                int b = random.nextInt(n);
                int la = label[a];
                int lb = label[b];
                if (random.nextBoolean()) {
                    assertEquals(la != lb, d.unite(a, b));
                    for (int i = 0; i < n; i++) if (label[i] == lb) label[i] = la;
                } else {
                    assertEquals(la == lb, d.same(a, b));
                    assertEquals(Arrays.stream(label).filter(l -> l == la).count(), d.size(a));
                }
            }
            assertEquals(Arrays.stream(label).distinct().count(), d.components());
        }
        DisjointSetUnion chain = new DisjointSetUnion(1_000_000);
        for (int i = 1; i < 1_000_000; i++) chain.unite(i - 1, i);
        assertEquals(1_000_000, chain.size(0));
        assertEquals(1, chain.components());
    }
}
