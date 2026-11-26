package algorithms.graphalgorithms;

import static algorithms.graphalgorithms.WeightedTestSupport.INF;
import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertTrue;

import algorithms.graphalgorithms.MinimumSpanningTree.SpanningForest;
import algorithms.graphalgorithms.Weighted.Edge;
import algorithms.trees.DisjointSetUnion;
import java.util.Arrays;
import java.util.List;
import java.util.OptionalLong;
import java.util.Random;
import org.junit.jupiter.api.Test;

class MinimumSpanningTreeTest {

    @Test
    void allAlgorithmsMatchBruteForce() {
        List<Edge> edges = List.of(new Edge(0, 1, 4), new Edge(0, 2, 1), new Edge(1, 2, 2), new Edge(1, 3, 5), new Edge(2, 3, 8), new Edge(3, 4, 3));
        assertEquals(11, MinimumSpanningTree.kruskal(5, edges).weight());
        assertEquals(11, MinimumSpanningTree.prim(5, edges).weight());
        assertEquals(11, MinimumSpanningTree.boruvka(5, edges).weight());
        assertEquals(OptionalLong.of(3), MinimumSpanningTree.primDense(new long[][] {{INF, 4, 1}, {4, INF, 2}, {1, 2, INF}}));
        assertTrue(MinimumSpanningTree.primDense(new long[][] {{INF, INF}, {INF, INF}}).isEmpty());
        Random random = new Random(605);
        for (int iteration = 0; iteration < 300; iteration++) {
            int n = 1 + random.nextInt(7);
            int m = random.nextInt(11);
            List<Edge> edgesR = WeightedTestSupport.randomEdges(n, m, -5, 10, random);
            DisjointSetUnion all = new DisjointSetUnion(n);
            for (Edge e : edgesR) all.unite(e.from(), e.to());
            int components = all.components();
            Long best = null;
            for (int mask = 0; mask < (1 << m); mask++) {
                if (Integer.bitCount(mask) != n - components) continue;
                DisjointSetUnion dsu = new DisjointSetUnion(n);
                long total = 0;
                boolean forest = true;
                for (int i = 0; i < m && forest; i++) {
                    if (((mask >> i) & 1) == 0) continue;
                    forest = dsu.unite(edgesR.get(i).from(), edgesR.get(i).to());
                    total += edgesR.get(i).weight();
                }
                if (forest && (best == null || total < best)) best = total;
            }
            for (SpanningForest forest : List.of(MinimumSpanningTree.kruskal(n, edgesR), MinimumSpanningTree.prim(n, edgesR), MinimumSpanningTree.boruvka(n, edgesR))) {
                assertEquals(best, forest.weight());
                assertEquals(components, forest.components());
                DisjointSetUnion dsu = new DisjointSetUnion(n);
                long total = 0;
                for (int id : forest.edges()) {
                    assertTrue(dsu.unite(edgesR.get(id).from(), edgesR.get(id).to()));
                    total += edgesR.get(id).weight();
                }
                assertEquals(forest.weight(), total);
                assertEquals(components, dsu.components());
            }
            long[][] matrix = new long[n][n];
            for (long[] row : matrix) Arrays.fill(row, INF);
            for (Edge e : edgesR) {
                if (e.from() == e.to()) continue;
                long w = Math.min(matrix[e.from()][e.to()], e.weight());
                matrix[e.from()][e.to()] = w;
                matrix[e.to()][e.from()] = w;
            }
            OptionalLong dense = MinimumSpanningTree.primDense(matrix);
            assertEquals(components == 1, dense.isPresent());
            if (dense.isPresent()) assertEquals(best, dense.getAsLong());
        }
    }
}
