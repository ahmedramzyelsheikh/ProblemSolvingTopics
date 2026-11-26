package algorithms.graphalgorithms;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertTrue;

import java.util.List;
import java.util.Random;
import org.junit.jupiter.api.Test;

class StronglyConnectedComponentsTest {

    @Test
    void tarjanAndKosarajuAgreeWithMutualReachability() {
        var graph = ConnectivityTestSupport.directed(6, new int[][] {{0, 1}, {1, 2}, {2, 0}, {2, 3}, {3, 4}, {4, 3}, {5, 4}});
        for (var scc : List.of(StronglyConnectedComponents.tarjan(graph), StronglyConnectedComponents.kosaraju(graph))) {
            assertEquals(3, scc.count());
            assertEquals(scc.component()[0], scc.component()[2]);
            assertEquals(scc.component()[3], scc.component()[4]);
            assertTrue(scc.component()[0] < scc.component()[3]);
            assertTrue(scc.component()[5] < scc.component()[4]);
        }
        Random random = new Random(611);
        for (int iteration = 0; iteration < 300; iteration++) {
            int n = 1 + random.nextInt(15);
            int[][] edges = ConnectivityTestSupport.randomEdges(n, random.nextInt(30), random);
            var g = ConnectivityTestSupport.directed(n, edges);
            boolean[][] r = ConnectivityTestSupport.reach(n, edges, true, -1, -1);
            for (var scc : List.of(StronglyConnectedComponents.tarjan(g), StronglyConnectedComponents.kosaraju(g))) {
                for (int u = 0; u < n; u++)
                    for (int v = 0; v < n; v++) assertEquals(r[u][v] && r[v][u], scc.component()[u] == scc.component()[v]);
                for (int c = 0; c < scc.count(); c++) for (int d : scc.dag().get(c)) assertTrue(c < d);
                for (int[] e : edges) assertTrue(scc.component()[e[0]] <= scc.component()[e[1]]);
            }
        }
    }
}
