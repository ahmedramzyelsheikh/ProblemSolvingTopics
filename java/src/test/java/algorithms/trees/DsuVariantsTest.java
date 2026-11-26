package algorithms.trees;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertFalse;
import static org.junit.jupiter.api.Assertions.assertTrue;

import java.util.ArrayList;
import java.util.List;
import java.util.Optional;
import java.util.OptionalLong;
import java.util.Random;
import org.junit.jupiter.api.Test;

class DsuVariantsTest {

    @Test
    void rollbackRestoresEarlierStates() {
        RollbackDsu dsu = new RollbackDsu(4);
        int empty = dsu.snapshot();
        assertTrue(dsu.unite(0, 1));
        int afterFirst = dsu.snapshot();
        assertTrue(dsu.unite(2, 3));
        assertFalse(dsu.unite(1, 0));
        assertTrue(dsu.unite(1, 2));
        assertEquals(1, dsu.components());
        dsu.rollback(afterFirst);
        assertEquals(3, dsu.components());
        assertTrue(dsu.same(0, 1));
        assertFalse(dsu.same(2, 3));
        dsu.rollback(empty);
        assertEquals(4, dsu.components());
        Random random = new Random(451);
        for (int iteration = 0; iteration < 100; iteration++) {
            int n = 1 + random.nextInt(20);
            RollbackDsu d = new RollbackDsu(n);
            List<int[]> labels = new ArrayList<>();
            int[] first = new int[n];
            for (int i = 0; i < n; i++) first[i] = i;
            labels.add(first);
            List<Integer> snapshots = new ArrayList<>(List.of(d.snapshot()));
            for (int step = 0; step < 100; step++) {
                int op = random.nextInt(5);
                if (op == 0 && snapshots.size() > 1) {
                    int target = snapshots.remove(snapshots.size() - 1);
                    labels.remove(labels.size() - 1);
                    d.rollback(target);
                } else if (op == 1) {
                    snapshots.add(d.snapshot());
                    labels.add(labels.get(labels.size() - 1).clone());
                } else {
                    int a = random.nextInt(n);
                    int b = random.nextInt(n);
                    int[] label = labels.get(labels.size() - 1);
                    int la = label[a];
                    int lb = label[b];
                    assertEquals(la != lb, d.unite(a, b));
                    for (int i = 0; i < n; i++) if (label[i] == lb) label[i] = la;
                }
                int[] current = labels.get(labels.size() - 1);
                for (int a = 0; a < n; a++)
                    for (int b = 0; b < n; b++) assertEquals(current[a] == current[b], d.same(a, b));
            }
        }
    }

    @Test
    void weightedDifferencesStayConsistent() {
        WeightedDsu dsu = new WeightedDsu(4);
        assertTrue(dsu.unite(0, 1, 5));
        assertTrue(dsu.unite(1, 2, -2));
        assertEquals(OptionalLong.of(3), dsu.difference(0, 2));
        assertEquals(OptionalLong.of(-3), dsu.difference(2, 0));
        assertTrue(dsu.difference(0, 3).isEmpty());
        assertTrue(dsu.unite(0, 2, 3));
        assertFalse(dsu.unite(0, 2, 4));
        Random random = new Random(452);
        for (int iteration = 0; iteration < 200; iteration++) {
            int n = 1 + random.nextInt(30);
            long[] hidden = new long[n];
            for (int i = 0; i < n; i++) hidden[i] = random.nextInt(100);
            WeightedDsu d = new WeightedDsu(n);
            for (int step = 0; step < 60; step++) {
                int a = random.nextInt(n);
                int b = random.nextInt(n);
                long truth = hidden[b] - hidden[a];
                OptionalLong known = d.difference(a, b);
                if (known.isPresent()) assertEquals(truth, known.getAsLong());
                boolean lie = random.nextInt(4) == 0;
                assertEquals(!lie || known.isEmpty(), d.unite(a, b, lie ? truth + 1 : truth));
                if (lie && known.isEmpty()) d = new WeightedDsu(n);
            }
        }
    }

    @Test
    void parityDetectsOddCycles() {
        ParityDsu dsu = new ParityDsu(3);
        assertTrue(dsu.unite(0, 1, true));
        assertTrue(dsu.unite(1, 2, true));
        assertEquals(Optional.of(false), dsu.different(0, 2));
        assertFalse(dsu.unite(0, 2, true));
        assertTrue(dsu.unite(0, 2, false));
        Random random = new Random(453);
        for (int iteration = 0; iteration < 200; iteration++) {
            int n = 2 + random.nextInt(20);
            int[] colour = new int[n];
            for (int i = 0; i < n; i++) colour[i] = random.nextInt(2);
            ParityDsu d = new ParityDsu(n);
            for (int step = 0; step < 60; step++) {
                int a = random.nextInt(n);
                int b = random.nextInt(n);
                boolean truth = colour[a] != colour[b];
                Optional<Boolean> known = d.different(a, b);
                known.ifPresent(k -> assertEquals(truth, k));
                assertTrue(d.unite(a, b, truth));
                if (known.isPresent()) assertFalse(d.unite(a, b, !truth));
            }
        }
    }
}
