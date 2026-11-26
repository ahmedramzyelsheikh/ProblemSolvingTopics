package algorithms.graphs;

import static org.junit.jupiter.api.Assertions.assertArrayEquals;
import static org.junit.jupiter.api.Assertions.assertThrows;

import algorithms.graphs.ZeroOneBfs.Edge;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;
import java.util.Random;
import org.junit.jupiter.api.Test;

class ZeroOneBfsTest {

    @Test
    void matchesBellmanFord() {
        List<List<Edge>> graph = new ArrayList<>();
        for (int i = 0; i < 4; i++) graph.add(new ArrayList<>());
        graph.get(0).add(new Edge(1, 1));
        graph.get(0).add(new Edge(2, 0));
        graph.get(2).add(new Edge(1, 0));
        graph.get(1).add(new Edge(3, 1));
        assertArrayEquals(new int[] {0, 0, 0, 1}, ZeroOneBfs.run(graph, 0));
        graph.get(3).add(new Edge(0, 2));
        assertThrows(IllegalArgumentException.class, () -> ZeroOneBfs.run(graph, 0));
        Random random = new Random(505);
        for (int iteration = 0; iteration < 300; iteration++) {
            int n = 1 + random.nextInt(25);
            List<List<Edge>> g = new ArrayList<>();
            for (int i = 0; i < n; i++) g.add(new ArrayList<>());
            int m = random.nextInt(60);
            for (int i = 0; i < m; i++) g.get(random.nextInt(n)).add(new Edge(random.nextInt(n), random.nextInt(2)));
            int source = random.nextInt(n);
            int[] d = new int[n];
            Arrays.fill(d, -1);
            d[source] = 0;
            for (int round = 0; round < n; round++)
                for (int u = 0; u < n; u++) {
                    if (d[u] == -1) continue;
                    for (Edge e : g.get(u)) if (d[e.to()] == -1 || d[u] + e.weight() < d[e.to()]) d[e.to()] = d[u] + e.weight();
                }
            assertArrayEquals(d, ZeroOneBfs.run(g, source));
        }
    }
}
