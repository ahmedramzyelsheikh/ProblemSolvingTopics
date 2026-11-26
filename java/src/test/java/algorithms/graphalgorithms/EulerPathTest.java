package algorithms.graphalgorithms;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertTrue;

import java.util.ArrayList;
import java.util.List;
import java.util.Optional;
import java.util.Random;
import org.junit.jupiter.api.Test;

class EulerPathTest {

    @Test
    void pathsAndCircuits() {
        int[][] edges = {{0, 1}, {1, 2}, {2, 0}, {0, 3}};
        List<Integer> path = EulerPath.find(4, edges, false).orElseThrow();
        assertTrue(usesEveryEdgeOnce(edges, path, false));
        assertTrue(path.get(0) == 0 || path.get(0) == 3);
        assertEquals(3, EulerPath.find(4, edges, false, 3).orElseThrow().get(0));
        assertTrue(EulerPath.find(4, edges, false, 1).isEmpty());
        assertEquals(Optional.of(List.of(1, 2, 0, 1)), EulerPath.find(3, new int[][] {{0, 1}, {1, 2}, {2, 0}}, true, 1));
        assertTrue(EulerPath.find(4, new int[][] {{0, 1}, {2, 3}}, true).isEmpty());
        assertEquals(Optional.of(List.of(0)), EulerPath.find(3, new int[0][], true));
        Random random = new Random(615);
        for (int iteration = 0; iteration < 400; iteration++) {
            int n = 1 + random.nextInt(5);
            int[][] edgesR = ConnectivityTestSupport.randomEdges(n, random.nextInt(7), random);
            for (boolean directed : new boolean[] {true, false}) {
                var got = EulerPath.find(n, edgesR, directed);
                assertEquals(bruteForce(n, edgesR, directed), got.isPresent());
                got.ifPresent(p -> assertTrue(usesEveryEdgeOnce(edgesR, p, directed)));
            }
        }
    }

    private static long key(int u, int v, boolean directed) {
        return directed ? u * 100L + v : Math.min(u, v) * 100L + Math.max(u, v);
    }

    private static boolean usesEveryEdgeOnce(int[][] edges, List<Integer> path, boolean directed) {
        if (path.size() != edges.length + 1) return false;
        List<Long> available = new ArrayList<>();
        for (int[] e : edges) available.add(key(e[0], e[1], directed));
        for (int i = 1; i < path.size(); i++) if (!available.remove(Long.valueOf(key(path.get(i - 1), path.get(i), directed)))) return false;
        return true;
    }

    private static boolean bruteForce(int n, int[][] edges, boolean directed) {
        boolean[] used = new boolean[edges.length];
        for (int s = 0; s < n; s++) if (extend(edges, used, directed, s, 0)) return true;
        return false;
    }

    private static boolean extend(int[][] edges, boolean[] used, boolean directed, int u, int depth) {
        if (depth == edges.length) return true;
        for (int id = 0; id < edges.length; id++) {
            if (used[id]) continue;
            int next = edges[id][0] == u ? edges[id][1] : !directed && edges[id][1] == u ? edges[id][0] : -1;
            if (next == -1) continue;
            used[id] = true;
            if (extend(edges, used, directed, next, depth + 1)) return true;
            used[id] = false;
        }
        return false;
    }
}
