package algorithms.flows;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertTrue;

import java.util.ArrayList;
import java.util.List;
import java.util.Random;
import org.junit.jupiter.api.Test;

class GeneralMatchingTest {

    private static int brute(int n, boolean[][] edge) {
        int[] best = new int[1 << n];
        for (int mask = 1; mask < (1 << n); mask++) {
            int v = 0;
            while ((mask >> v & 1) == 0) v++;
            int rest = mask & ~(1 << v);
            best[mask] = best[rest];
            for (int u = v + 1; u < n; u++) {
                if ((rest >> u & 1) == 1 && edge[v][u]) best[mask] = Math.max(best[mask], 1 + best[rest & ~(1 << u)]);
            }
        }
        return best[(1 << n) - 1];
    }

    private static List<List<Integer>> emptyLists(int n) {
        List<List<Integer>> lists = new ArrayList<>();
        for (int i = 0; i < n; i++) lists.add(new ArrayList<>());
        return lists;
    }

    @Test
    void oddCycleWithATail() {
        List<List<Integer>> adjacency = List.of(List.of(1, 4), List.of(0, 2), List.of(1, 3, 5), List.of(2, 4), List.of(3, 0), List.of(2));
        assertEquals(3, GeneralMatching.size(GeneralMatching.solve(6, adjacency)));
    }

    @Test
    void matchesBitmaskDp() {
        Random random = new Random(11701);
        for (int iteration = 0; iteration < 500; iteration++) {
            int n = 1 + random.nextInt(12);
            boolean[][] edge = new boolean[n][n];
            List<List<Integer>> lists = emptyLists(n);
            int density = 1 + random.nextInt(4);
            for (int u = 0; u < n; u++) {
                for (int v = u + 1; v < n; v++) {
                    if (random.nextInt(5) >= density) continue;
                    edge[u][v] = true;
                    edge[v][u] = true;
                    lists.get(u).add(v);
                    lists.get(v).add(u);
                }
            }
            int[] match = GeneralMatching.solve(n, lists);
            for (int v = 0; v < n; v++) {
                if (match[v] < 0) continue;
                assertEquals(v, match[match[v]]);
                assertTrue(edge[v][match[v]]);
            }
            assertEquals(brute(n, edge), GeneralMatching.size(match));
        }
    }

    @Test
    void agreesWithHopcroftKarpOnBipartiteGraphs() {
        Random random = new Random(11702);
        for (int iteration = 0; iteration < 50; iteration++) {
            int left = 1 + random.nextInt(60);
            int right = 1 + random.nextInt(60);
            List<List<Integer>> bipartite = emptyLists(left);
            List<List<Integer>> lists = emptyLists(left + right);
            int edges = random.nextInt(300);
            for (int i = 0; i < edges; i++) {
                int u = random.nextInt(left);
                int v = random.nextInt(right);
                bipartite.get(u).add(v);
                lists.get(u).add(left + v);
                lists.get(left + v).add(u);
            }
            assertEquals(BipartiteMatching.hopcroftKarp(left, right, bipartite).size(), GeneralMatching.size(GeneralMatching.solve(left + right, lists)));
        }
    }
}
