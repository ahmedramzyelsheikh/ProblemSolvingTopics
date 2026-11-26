package algorithms.graphalgorithms;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertThrows;
import static org.junit.jupiter.api.Assertions.assertTrue;

import java.util.Arrays;
import java.util.OptionalLong;
import java.util.Random;
import org.junit.jupiter.api.Test;

class FunctionalGraphTest {

    @Test
    void cyclesTailsAndSteps() {
        FunctionalGraph g = new FunctionalGraph(new int[] {1, 2, 0, 2, 3, 5});
        assertEquals(2, g.cycleCount());
        assertEquals(3, g.cycleLength(4));
        assertEquals(2, g.distanceToCycle(4));
        assertEquals(2, g.cycleEntry(4));
        assertTrue(g.onCycle(5));
        assertEquals(OptionalLong.of(4), g.steps(4, 1));
        assertEquals(OptionalLong.of(1), g.steps(4, 3));
        assertTrue(g.steps(3, 4).isEmpty());
        assertTrue(g.steps(0, 5).isEmpty());
        assertThrows(IndexOutOfBoundsException.class, () -> new FunctionalGraph(new int[] {3}));
        Random random = new Random(616);
        for (int iteration = 0; iteration < 300; iteration++) {
            int n = 1 + random.nextInt(15);
            int[] next = new int[n];
            for (int i = 0; i < n; i++) next[i] = random.nextInt(n);
            FunctionalGraph f = new FunctionalGraph(next);
            boolean[] onCycle = new boolean[n];
            for (int x = 0; x < n; x++) {
                int y = next[x];
                for (int s = 0; s < n; s++, y = next[y]) if (y == x) onCycle[x] = true;
            }
            for (int u = 0; u < n; u++) {
                int[] first = new int[n];
                Arrays.fill(first, -1);
                int v = u;
                for (int step = 0; step <= 2 * n; step++) {
                    if (first[v] == -1) first[v] = step;
                    v = next[v];
                }
                int tail = 0;
                for (int x = u; !onCycle[x]; x = next[x]) tail++;
                assertEquals(tail, f.distanceToCycle(u));
                assertEquals(onCycle[u], f.onCycle(u));
                for (int t = 0; t < n; t++) {
                    OptionalLong got = f.steps(u, t);
                    assertEquals(first[t] != -1, got.isPresent());
                    if (got.isPresent()) assertEquals(first[t], got.getAsLong());
                }
            }
        }
    }
}
