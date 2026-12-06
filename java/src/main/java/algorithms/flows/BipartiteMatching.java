package algorithms.flows;

import java.util.ArrayDeque;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;

/** A matching between left vertices 0 .. L − 1 and right vertices 0 .. R − 1 (−1 = unmatched). */
public final class BipartiteMatching {

    private final List<List<Integer>> adjacency;
    private final int[] matchLeft;
    private final int[] matchRight;
    private int size;

    private BipartiteMatching(int left, int right, List<List<Integer>> adjacency) {
        this.adjacency = adjacency;
        matchLeft = new int[left];
        matchRight = new int[right];
        Arrays.fill(matchLeft, -1);
        Arrays.fill(matchRight, -1);
    }

    public int size() {
        return size;
    }

    public int[] matchLeft() {
        return matchLeft.clone();
    }

    public int[] matchRight() {
        return matchRight.clone();
    }

    /** Kuhn's algorithm: one augmenting-path DFS per left vertex, O(V·E). */
    public static BipartiteMatching kuhn(int left, int right, List<List<Integer>> adjacency) {
        BipartiteMatching m = new BipartiteMatching(left, right, adjacency);
        int[] visited = new int[left];
        Arrays.fill(visited, -1);
        for (int u = 0; u < left; u++) {
            if (m.tryAugment(u, u, visited)) m.size++;
        }
        return m;
    }

    private boolean tryAugment(int u, int stamp, int[] visited) {
        if (visited[u] == stamp) return false;
        visited[u] = stamp;
        for (int v : adjacency.get(u)) {
            if (matchRight[v] >= 0 && !tryAugment(matchRight[v], stamp, visited)) continue;
            matchLeft[u] = v;
            matchRight[v] = u;
            return true;
        }
        return false;
    }

    /** Hopcroft–Karp: BFS layers from all free left vertices, then disjoint augmenting paths, O(E√V). */
    public static BipartiteMatching hopcroftKarp(int left, int right, List<List<Integer>> adjacency) {
        BipartiteMatching m = new BipartiteMatching(left, right, adjacency);
        int[] layer = new int[left];
        int[] next = new int[left];
        while (m.bfs(layer)) {
            Arrays.fill(next, 0);
            for (int u = 0; u < left; u++) {
                if (m.matchLeft[u] < 0 && m.dfs(u, layer, next)) m.size++;
            }
        }
        return m;
    }

    private boolean bfs(int[] layer) {
        ArrayDeque<Integer> queue = new ArrayDeque<>();
        boolean found = false;
        for (int u = 0; u < matchLeft.length; u++) {
            layer[u] = matchLeft[u] < 0 ? 0 : -1;
            if (layer[u] == 0) queue.add(u);
        }
        while (!queue.isEmpty()) {
            int u = queue.poll();
            for (int v : adjacency.get(u)) {
                int w = matchRight[v];
                if (w < 0) {
                    found = true;
                } else if (layer[w] < 0) {
                    layer[w] = layer[u] + 1;
                    queue.add(w);
                }
            }
        }
        return found;
    }

    private boolean dfs(int u, int[] layer, int[] next) {
        List<Integer> edges = adjacency.get(u);
        for (; next[u] < edges.size(); next[u]++) {
            int v = edges.get(next[u]);
            int w = matchRight[v];
            if (w >= 0 && (layer[w] != layer[u] + 1 || !dfs(w, layer, next))) continue;
            matchLeft[u] = v;
            matchRight[v] = u;
            return true;
        }
        layer[u] = -1;
        return false;
    }

    /** König: a minimum vertex cover {left part, right part} built from this maximum matching. */
    public List<List<Integer>> minimumVertexCover() {
        boolean[] seenLeft = new boolean[matchLeft.length];
        boolean[] seenRight = new boolean[matchRight.length];
        ArrayDeque<Integer> queue = new ArrayDeque<>();
        for (int u = 0; u < matchLeft.length; u++) {
            if (matchLeft[u] >= 0) continue;
            seenLeft[u] = true;
            queue.add(u);
        }
        while (!queue.isEmpty()) {
            int u = queue.poll();
            for (int v : adjacency.get(u)) {
                if (seenRight[v] || matchLeft[u] == v) continue;
                seenRight[v] = true;
                int w = matchRight[v];
                if (w < 0 || seenLeft[w]) continue;
                seenLeft[w] = true;
                queue.add(w);
            }
        }
        List<Integer> coverLeft = new ArrayList<>();
        List<Integer> coverRight = new ArrayList<>();
        for (int u = 0; u < matchLeft.length; u++) {
            if (!seenLeft[u]) coverLeft.add(u);
        }
        for (int v = 0; v < matchRight.length; v++) {
            if (seenRight[v]) coverRight.add(v);
        }
        return List.of(coverLeft, coverRight);
    }
}
