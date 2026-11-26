package algorithms.graphs;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertTrue;

import java.util.ArrayList;
import java.util.List;
import java.util.Optional;
import java.util.Random;
import org.junit.jupiter.api.Test;

class TopologicalSortTest {

    @Test
    void ordersAndCycleRejection() {
        var dag = GraphBuilder.fromEdges(6, new int[][] {{5, 2}, {5, 0}, {4, 0}, {4, 1}, {2, 3}, {3, 1}}, true);
        assertEquals(Optional.of(List.of(4, 5, 0, 2, 3, 1)), TopologicalSort.smallest(dag));
        assertTrue(respects(dag, TopologicalSort.kahn(dag).orElseThrow()));
        assertTrue(respects(dag, TopologicalSort.byDfs(dag).orElseThrow()));
        var cyclic = GraphBuilder.fromEdges(3, new int[][] {{0, 1}, {1, 2}, {2, 1}}, true);
        assertTrue(TopologicalSort.kahn(cyclic).isEmpty());
        assertTrue(TopologicalSort.byDfs(cyclic).isEmpty());
        assertTrue(TopologicalSort.smallest(GraphBuilder.fromEdges(1, new int[][] {{0, 0}}, true)).isEmpty());
        Random random = new Random(506);
        for (int iteration = 0; iteration < 300; iteration++) {
            int n = 1 + random.nextInt(8);
            var g = GraphBuilder.fromEdges(n, GraphTestSupport.randomEdges(n, random.nextInt(12), random), true);
            boolean cyclicGraph = GraphTestSupport.hasCycle(g);
            var kahn = TopologicalSort.kahn(g);
            var dfs = TopologicalSort.byDfs(g);
            var smallest = TopologicalSort.smallest(g);
            assertEquals(!cyclicGraph, kahn.isPresent());
            assertEquals(!cyclicGraph, dfs.isPresent());
            assertEquals(!cyclicGraph, smallest.isPresent());
            if (cyclicGraph) continue;
            assertTrue(respects(g, kahn.get()));
            assertTrue(respects(g, dfs.get()));
            assertEquals(firstValid(g), smallest.get());
        }
    }

    private static boolean respects(List<List<Integer>> g, List<Integer> order) {
        if (order.size() != g.size()) return false;
        int[] position = new int[g.size()];
        for (int i = 0; i < order.size(); i++) position[order.get(i)] = i;
        for (int u = 0; u < g.size(); u++)
            for (int v : g.get(u)) if (position[u] >= position[v]) return false;
        return true;
    }

    private static List<Integer> firstValid(List<List<Integer>> g) {
        int n = g.size();
        int[] p = new int[n];
        for (int i = 0; i < n; i++) p[i] = i;
        while (true) {
            List<Integer> candidate = new ArrayList<>();
            for (int x : p) candidate.add(x);
            if (respects(g, candidate)) return candidate;
            int i = n - 2;
            while (i >= 0 && p[i] >= p[i + 1]) i--;
            if (i < 0) return null;
            int j = n - 1;
            while (p[j] <= p[i]) j--;
            int t = p[i];
            p[i] = p[j];
            p[j] = t;
            for (int a = i + 1, b = n - 1; a < b; a++, b--) {
                t = p[a];
                p[a] = p[b];
                p[b] = t;
            }
        }
    }
}
