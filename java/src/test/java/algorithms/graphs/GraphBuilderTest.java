package algorithms.graphs;

import static org.junit.jupiter.api.Assertions.assertArrayEquals;
import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertThrows;

import java.util.List;
import java.util.Random;
import org.junit.jupiter.api.Test;

class GraphBuilderTest {

    @Test
    void representationsAgree() {
        int[][] edges = {{0, 1}, {1, 2}, {2, 0}, {2, 2}};
        var directed = GraphBuilder.fromEdges(3, edges, true);
        assertEquals(List.of(0, 2), directed.get(2));
        assertArrayEquals(new int[] {1, 1, 2}, GraphBuilder.inDegrees(directed));
        assertEquals(List.of(1, 0, 2, 2), GraphBuilder.fromEdges(3, edges, false).get(2));
        int[][] matrix = GraphBuilder.adjacencyMatrix(3, edges, false);
        assertEquals(1, matrix[0][2]);
        assertEquals(1, matrix[2][2]);
        assertThrows(IndexOutOfBoundsException.class, () -> GraphBuilder.fromEdges(2, new int[][] {{0, 2}}, true));
        Random random = new Random(501);
        for (int iteration = 0; iteration < 200; iteration++) {
            int n = 1 + random.nextInt(20);
            int[][] randomEdges = GraphTestSupport.randomEdges(n, random.nextInt(60), random);
            for (boolean isDirected : new boolean[] {true, false}) {
                var lists = GraphBuilder.fromEdges(n, randomEdges, isDirected);
                int[][] m = GraphBuilder.adjacencyMatrix(n, randomEdges, isDirected);
                CompressedGraph compressed = new CompressedGraph(n, randomEdges, isDirected);
                assertEquals(n, compressed.vertexCount());
                for (int u = 0; u < n; u++) {
                    assertArrayEquals(lists.get(u).stream().mapToInt(Integer::intValue).toArray(), compressed.neighbours(u));
                    for (int v = 0; v < n; v++) {
                        final int target = v;
                        long count = lists.get(u).stream().filter(x -> x == target).count();
                        assertEquals(!isDirected && u == v ? count / 2 : count, m[u][v]);
                    }
                }
            }
        }
    }
}
