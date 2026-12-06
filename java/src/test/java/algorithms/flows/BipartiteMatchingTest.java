package algorithms.flows;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertTrue;

import java.util.ArrayList;
import java.util.List;
import java.util.Random;
import org.junit.jupiter.api.Test;

class BipartiteMatchingTest {

    private static int bruteMatching(int left, int right, List<List<Integer>> adjacency) {
        int[] best = new int[1 << right];
        for (int u = 0; u < left; u++) {
            int[] next = best.clone();
            for (int mask = 0; mask < (1 << right); mask++) {
                for (int v : adjacency.get(u)) {
                    if ((mask >> v & 1) == 0) next[mask | 1 << v] = Math.max(next[mask | 1 << v], best[mask] + 1);
                }
            }
            best = next;
        }
        int max = 0;
        for (int x : best) max = Math.max(max, x);
        return max;
    }

    private static void checkMatching(List<List<Integer>> adjacency, BipartiteMatching m) {
        int[] matchLeft = m.matchLeft();
        int[] matchRight = m.matchRight();
        int count = 0;
        for (int u = 0; u < matchLeft.length; u++) {
            int v = matchLeft[u];
            if (v < 0) continue;
            count++;
            assertTrue(adjacency.get(u).contains(v));
            assertEquals(u, matchRight[v]);
        }
        assertEquals(m.size(), count);
    }

    @Test
    void maximumMatchingsAndKoenigCover() {
        Random random = new Random(11401);
        for (int iteration = 0; iteration < 400; iteration++) {
            int left = random.nextInt(8);
            int right = random.nextInt(8);
            List<List<Integer>> adjacency = new ArrayList<>();
            for (int u = 0; u < left; u++) {
                List<Integer> list = new ArrayList<>();
                for (int v = 0; v < right; v++) {
                    if (random.nextInt(3) == 0) list.add(v);
                }
                adjacency.add(list);
            }
            int expected = bruteMatching(left, right, adjacency);
            BipartiteMatching a = BipartiteMatching.kuhn(left, right, adjacency);
            BipartiteMatching b = BipartiteMatching.hopcroftKarp(left, right, adjacency);
            assertEquals(expected, a.size());
            assertEquals(expected, b.size());
            checkMatching(adjacency, a);
            checkMatching(adjacency, b);
            List<List<Integer>> cover = b.minimumVertexCover();
            assertEquals(expected, cover.get(0).size() + cover.get(1).size());
            for (int u = 0; u < left; u++) {
                for (int v : adjacency.get(u)) assertTrue(cover.get(0).contains(u) || cover.get(1).contains(v));
            }
        }
    }

    @Test
    void hopcroftKarpAgreesWithKuhnOnLargerGraphs() {
        Random random = new Random(11402);
        for (int iteration = 0; iteration < 30; iteration++) {
            int left = 1 + random.nextInt(300);
            int right = 1 + random.nextInt(300);
            List<List<Integer>> adjacency = new ArrayList<>();
            for (int u = 0; u < left; u++) adjacency.add(new ArrayList<>());
            int edges = random.nextInt(2000);
            for (int i = 0; i < edges; i++) adjacency.get(random.nextInt(left)).add(random.nextInt(right));
            assertEquals(BipartiteMatching.kuhn(left, right, adjacency).size(), BipartiteMatching.hopcroftKarp(left, right, adjacency).size());
        }
    }
}
