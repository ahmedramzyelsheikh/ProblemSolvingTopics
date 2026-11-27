package algorithms.advancedtrees;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertFalse;
import static org.junit.jupiter.api.Assertions.assertTrue;

import java.util.ArrayList;
import java.util.Arrays;
import java.util.Collections;
import java.util.HashSet;
import java.util.List;
import java.util.Random;
import java.util.Set;
import org.junit.jupiter.api.Test;

class LinkCutTreeTest {

    private static List<Integer> brutePath(List<Set<Integer>> adjacency, int u, int v) {
        int[] parent = new int[adjacency.size()];
        Arrays.fill(parent, -2);
        List<Integer> queue = new ArrayList<>(List.of(u));
        parent[u] = -1;
        for (int i = 0; i < queue.size(); i++) {
            for (int w : adjacency.get(queue.get(i))) {
                if (parent[w] == -2) {
                    parent[w] = queue.get(i);
                    queue.add(w);
                }
            }
        }
        if (parent[v] == -2) return List.of();
        List<Integer> path = new ArrayList<>();
        for (int x = v; x != -1; x = parent[x]) path.add(x);
        Collections.reverse(path);
        return path;
    }

    @Test
    void maintainsADynamicForest() {
        LinkCutTree small = new LinkCutTree(new long[] {1, 2, 3, 4});
        assertTrue(small.link(0, 1));
        assertTrue(small.link(1, 2));
        assertTrue(small.link(1, 3));
        assertFalse(small.link(2, 3));
        assertEquals(9, small.pathSum(2, 3));
        assertEquals(1, small.lca(0, 2, 3));
        assertTrue(small.cut(1, 2));
        assertFalse(small.cut(0, 2));
        assertFalse(small.connected(0, 2));
        Random random = new Random(816);
        for (int iteration = 0; iteration < 60; iteration++) {
            int n = 1 + random.nextInt(30);
            long[] value = new long[n];
            for (int i = 0; i < n; i++) value[i] = random.nextInt(21) - 10;
            LinkCutTree tree = new LinkCutTree(value);
            List<Set<Integer>> adjacency = new ArrayList<>();
            for (int i = 0; i < n; i++) adjacency.add(new HashSet<>());
            for (int step = 0; step < 400; step++) {
                int u = random.nextInt(n);
                int v = random.nextInt(n);
                List<Integer> path = brutePath(adjacency, u, v);
                assertEquals(!path.isEmpty(), tree.connected(u, v));
                switch (random.nextInt(5)) {
                    case 0 -> {
                        assertEquals(path.isEmpty(), tree.link(u, v));
                        if (path.isEmpty()) {
                            adjacency.get(u).add(v);
                            adjacency.get(v).add(u);
                        }
                    }
                    case 1 -> {
                        boolean edge = adjacency.get(u).contains(v);
                        assertEquals(edge, tree.cut(u, v));
                        if (edge) {
                            adjacency.get(u).remove(v);
                            adjacency.get(v).remove(u);
                        }
                    }
                    case 2 -> {
                        value[u] = random.nextInt(21) - 10;
                        tree.set(u, value[u]);
                    }
                    case 3 -> {
                        if (!path.isEmpty()) {
                            long sum = 0;
                            for (int x : path) sum += value[x];
                            assertEquals(sum, tree.pathSum(u, v));
                        }
                    }
                    default -> {
                        if (!path.isEmpty()) {
                            int r = path.get(random.nextInt(path.size()));
                            List<Integer> toU = brutePath(adjacency, r, u);
                            List<Integer> toV = brutePath(adjacency, r, v);
                            int common = 0;
                            while (common < toU.size() && common < toV.size() && toU.get(common).equals(toV.get(common))) common++;
                            assertEquals(toU.get(common - 1), tree.lca(r, u, v));
                        }
                    }
                }
            }
        }
    }
}
