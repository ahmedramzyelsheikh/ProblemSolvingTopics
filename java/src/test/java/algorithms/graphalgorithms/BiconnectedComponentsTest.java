package algorithms.graphalgorithms;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertNotEquals;

import java.util.ArrayList;
import java.util.Arrays;
import java.util.HashSet;
import java.util.List;
import java.util.Random;
import java.util.Set;
import org.junit.jupiter.api.Test;

class BiconnectedComponentsTest {

    @Test
    void twoEdgeConnectedAndBlocks() {
        int[][] edges = {{0, 1}, {1, 2}, {2, 0}, {1, 3}, {3, 4}, {4, 5}, {5, 3}, {5, 6}};
        var twoEdge = BiconnectedComponents.twoEdgeConnected(7, edges);
        assertEquals(3, twoEdge.count());
        assertEquals(twoEdge.id()[0], twoEdge.id()[2]);
        assertEquals(twoEdge.id()[3], twoEdge.id()[5]);
        assertNotEquals(twoEdge.id()[1], twoEdge.id()[3]);
        List<String> blocks = new ArrayList<>();
        for (List<Integer> b : BiconnectedComponents.blocks(7, edges)) blocks.add(b.toString());
        blocks.sort(null);
        assertEquals(List.of("[0, 1, 2]", "[3]", "[4, 5, 6]", "[7]"), blocks);
        Random random = new Random(614);
        for (int iteration = 0; iteration < 300; iteration++) {
            int n = 1 + random.nextInt(9);
            int[][] edgesR = ConnectivityTestSupport.randomEdges(n, random.nextInt(13), random);
            var c = BiconnectedComponents.twoEdgeConnected(n, edgesR);
            boolean[][] base = ConnectivityTestSupport.reach(n, edgesR, false, -1, -1);
            List<boolean[][]> without = new ArrayList<>();
            for (int id = 0; id < edgesR.length; id++) without.add(ConnectivityTestSupport.reach(n, edgesR, false, id, -1));
            for (int u = 0; u < n; u++)
                for (int v = 0; v < n; v++) {
                    boolean together = base[u][v];
                    for (boolean[][] r : without) together &= r[u][v];
                    assertEquals(together, c.id()[u] == c.id()[v]);
                }
            int[] owner = new int[edgesR.length];
            Arrays.fill(owner, -1);
            List<List<Integer>> found = BiconnectedComponents.blocks(n, edgesR);
            for (int b = 0; b < found.size(); b++)
                for (int id : found.get(b)) {
                    assertEquals(-1, owner[id]);
                    owner[id] = b;
                }
            for (int o : owner) assertNotEquals(-1, o);
            List<boolean[][]> withoutVertex = new ArrayList<>();
            for (int v = 0; v < n; v++) withoutVertex.add(ConnectivityTestSupport.reach(n, edgesR, false, -1, v));
            for (int e = 0; e < edgesR.length; e++)
                for (int f = e + 1; f < edgesR.length; f++) {
                    boolean expected;
                    Set<Integer> ends = new HashSet<>(List.of(edgesR[e][0], edgesR[e][1], edgesR[f][0], edgesR[f][1]));
                    if (edgesR[e][0] == edgesR[e][1] || edgesR[f][0] == edgesR[f][1]) {
                        expected = false;
                    } else if (ends.size() <= 2) {
                        expected = true;
                    } else {
                        boolean separated = false;
                        for (int v = 0; v < n && !separated; v++) {
                            int a = edgesR[e][0] == v ? edgesR[e][1] : edgesR[e][0];
                            int b = edgesR[f][0] == v ? edgesR[f][1] : edgesR[f][0];
                            if (a == v || b == v) continue;
                            if (!withoutVertex.get(v)[a][b]) separated = true;
                        }
                        expected = !separated && base[edgesR[e][0]][edgesR[f][0]];
                    }
                    assertEquals(expected, owner[e] == owner[f]);
                }
        }
    }
}
