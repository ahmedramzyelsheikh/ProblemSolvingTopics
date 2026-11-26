package algorithms.graphalgorithms;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertTrue;

import java.util.ArrayList;
import java.util.List;
import java.util.Random;
import org.junit.jupiter.api.Test;

class BridgesTest {

    @Test
    void matchRemovalBruteForce() {
        int[][] edges = {{0, 1}, {1, 2}, {2, 0}, {1, 3}, {3, 4}, {4, 5}, {5, 3}, {5, 6}};
        var found = Bridges.find(7, edges);
        assertEquals(List.of(3, 7), found.bridges());
        assertEquals(List.of(1, 3, 5), found.articulationPoints());
        assertTrue(Bridges.find(2, new int[][] {{0, 1}, {1, 0}}).bridges().isEmpty());
        Random random = new Random(613);
        for (int iteration = 0; iteration < 300; iteration++) {
            int n = 1 + random.nextInt(10);
            int[][] edgesR = ConnectivityTestSupport.randomEdges(n, random.nextInt(14), random);
            var result = Bridges.find(n, edgesR);
            int base = ConnectivityTestSupport.countComponents(n, ConnectivityTestSupport.reach(n, edgesR, false, -1, -1), -1);
            List<Integer> bridges = new ArrayList<>();
            for (int id = 0; id < edgesR.length; id++)
                if (ConnectivityTestSupport.countComponents(n, ConnectivityTestSupport.reach(n, edgesR, false, id, -1), -1) > base) bridges.add(id);
            assertEquals(bridges, result.bridges());
            List<Integer> cuts = new ArrayList<>();
            for (int v = 0; v < n; v++) {
                boolean isolated = true;
                for (int[] e : edgesR) if ((e[0] == v) != (e[1] == v)) isolated = false;
                boolean[][] r = ConnectivityTestSupport.reach(n, edgesR, false, -1, v);
                if (ConnectivityTestSupport.countComponents(n, r, v) > base - (isolated ? 1 : 0)) cuts.add(v);
            }
            assertEquals(cuts, result.articulationPoints());
        }
    }
}
