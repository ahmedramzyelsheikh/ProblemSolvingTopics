package algorithms.dp;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertThrows;
import static org.junit.jupiter.api.Assertions.assertTrue;

import algorithms.dp.DagDp.WeightedArc;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.Collections;
import java.util.List;
import java.util.Random;
import org.junit.jupiter.api.Test;

class DagDpTest {

    private long[] bestLong;
    private long[] bestShort;
    private long[] ways;

    private void walk(List<WeightedArc> edges, int v, long length) {
        bestLong[v] = Math.max(bestLong[v], length);
        bestShort[v] = Math.min(bestShort[v], length);
        ways[v]++;
        for (WeightedArc e : edges) if (e.from() == v) walk(edges, e.to(), length + e.weight());
    }

    @Test
    void pathsMatchExhaustiveWalks() {
        List<WeightedArc> arcs = List.of(new WeightedArc(0, 1, 1), new WeightedArc(1, 3, 1), new WeightedArc(0, 2, 1), new WeightedArc(2, 3, 1), new WeightedArc(3, 4, 1), new WeightedArc(0, 4, 1));
        DagDp.DagPaths longest = DagDp.longestPaths(5, arcs, 0);
        assertEquals(3, longest.distance()[4]);
        assertEquals(4, DagDp.pathTo(longest, 0, 4).size());
        assertEquals(1, DagDp.shortestPaths(5, arcs, 0).distance()[4]);
        assertEquals(3, DagDp.countPaths(5, arcs, 0, 1_000_000_007)[4]);
        assertThrows(IllegalArgumentException.class, () -> DagDp.order(2, List.of(new WeightedArc(0, 1, 1), new WeightedArc(1, 0, 1))));
        Random random = new Random(907);
        for (int iteration = 0; iteration < 200; iteration++) {
            int n = 1 + random.nextInt(8);
            List<Integer> label = new ArrayList<>();
            for (int i = 0; i < n; i++) label.add(i);
            Collections.shuffle(label, random);
            List<WeightedArc> edges = new ArrayList<>();
            for (int i = 0; i < n; i++) {
                for (int j = i + 1; j < n; j++) if (random.nextInt(3) == 0) edges.add(new WeightedArc(label.get(i), label.get(j), random.nextInt(21) - 10));
            }
            int source = random.nextInt(n);
            bestLong = new long[n];
            bestShort = new long[n];
            ways = new long[n];
            Arrays.fill(bestLong, Long.MIN_VALUE);
            Arrays.fill(bestShort, Long.MAX_VALUE);
            walk(edges, source, 0);
            DagDp.DagPaths lp = DagDp.longestPaths(n, edges, source);
            DagDp.DagPaths sp = DagDp.shortestPaths(n, edges, source);
            long[] cp = DagDp.countPaths(n, edges, source, 1_000_000_007);
            for (int v = 0; v < n; v++) {
                assertEquals(bestLong[v], lp.distance()[v]);
                assertEquals(bestShort[v], sp.distance()[v]);
                assertEquals(ways[v], cp[v]);
                List<Integer> route = DagDp.pathTo(lp, source, v);
                if (bestLong[v] == Long.MIN_VALUE) {
                    assertTrue(route.isEmpty());
                    continue;
                }
                assertEquals(source, route.get(0));
                assertEquals(v, route.get(route.size() - 1));
                long length = 0;
                for (int i = 0; i + 1 < route.size(); i++) {
                    int from = route.get(i);
                    int to = route.get(i + 1);
                    length += edges.stream().filter(e -> e.from() == from && e.to() == to).findFirst().orElseThrow().weight();
                }
                assertEquals(bestLong[v], length);
            }
        }
    }
}
