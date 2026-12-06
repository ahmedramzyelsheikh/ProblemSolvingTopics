package algorithms.flows;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertTrue;

import java.util.ArrayList;
import java.util.HashMap;
import java.util.List;
import java.util.Map;
import java.util.Random;
import org.junit.jupiter.api.Test;

class DinicTest {

    @Test
    void agreesWithEdmondsKarp() {
        Random random = new Random(11101);
        for (int iteration = 0; iteration < 300; iteration++) {
            int n = 2 + random.nextInt(25);
            int m = random.nextInt(90);
            FlowNetwork a = new FlowNetwork(n);
            FlowNetwork b = new FlowNetwork(n);
            for (int i = 0; i < m; i++) {
                int u = random.nextInt(n);
                int v = random.nextInt(n);
                long c = random.nextInt(3) == 0 ? random.nextInt(1_000_000_000) : random.nextInt(10);
                a.addEdge(u, v, c);
                b.addEdge(u, v, c);
            }
            Dinic solver = new Dinic(a);
            long value = solver.maxFlow(0, n - 1);
            assertEquals(EdmondsKarp.maxFlow(b, 0, n - 1), value);
            FlowTestHelpers.checkValidFlow(a, 0, n - 1, value);
            int[] levels = solver.levels();
            assertTrue(levels[n - 1] < 0);
            long cut = 0;
            for (int id = 0; id < a.edgeCount(); id += 2) {
                if (levels[a.from(id)] >= 0 && levels[a.to(id)] < 0) cut += a.capacity(id);
            }
            assertEquals(value, cut);
        }
    }

    @Test
    void limitedFlowAndEdgeDisjointPaths() {
        FlowNetwork g = new FlowNetwork(2);
        g.addEdge(0, 1, 10);
        assertEquals(4, new Dinic(g).maxFlow(0, 1, 4));
        assertEquals(6, Dinic.run(g, 0, 1));

        Random random = new Random(11102);
        for (int iteration = 0; iteration < 200; iteration++) {
            int n = 2 + random.nextInt(8);
            List<int[]> edges = new ArrayList<>();
            int m = random.nextInt(20);
            for (int i = 0; i < m; i++) edges.add(new int[] {random.nextInt(n), random.nextInt(n)});
            FlowNetwork check = new FlowNetwork(n);
            for (int[] e : edges) check.addEdge(e[0], e[1], 1);
            long expected = EdmondsKarp.maxFlow(check, 0, n - 1);
            List<List<Integer>> paths = Dinic.edgeDisjointPaths(n, edges, 0, n - 1);
            assertEquals(expected, paths.size());
            Map<Long, Integer> available = new HashMap<>();
            for (int[] e : edges) available.merge((long) e[0] * 100 + e[1], 1, Integer::sum);
            for (List<Integer> path : paths) {
                assertEquals(0, path.get(0));
                assertEquals(n - 1, path.get(path.size() - 1));
                for (int i = 0; i + 1 < path.size(); i++) {
                    long key = (long) path.get(i) * 100 + path.get(i + 1);
                    available.merge(key, -1, Integer::sum);
                    assertTrue(available.get(key) >= 0);
                }
            }
        }
    }
}
