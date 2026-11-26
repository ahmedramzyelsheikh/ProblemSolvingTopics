package algorithms.trees;

import java.util.ArrayList;
import java.util.Collections;
import java.util.List;
import java.util.Random;

final class TreeTestSupport {

    private TreeTestSupport() {
    }

    static int[][] randomTreeEdges(int n, Random random) {
        List<Integer> label = new ArrayList<>();
        for (int i = 0; i < n; i++) label.add(i);
        Collections.shuffle(label, random);
        int[][] edges = new int[Math.max(0, n - 1)][];
        for (int v = 1; v < n; v++) edges[v - 1] = new int[] {label.get(random.nextInt(v)), label.get(v)};
        return edges;
    }

    static int[][] allPairsDistances(List<List<Integer>> adjacency) {
        int n = adjacency.size();
        int[][] d = new int[n][n];
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++) d[i][j] = i == j ? 0 : 1 << 29;
        for (int v = 0; v < n; v++)
            for (int u : adjacency.get(v)) d[v][u] = 1;
        for (int k = 0; k < n; k++)
            for (int i = 0; i < n; i++)
                for (int j = 0; j < n; j++) d[i][j] = Math.min(d[i][j], d[i][k] + d[k][j]);
        return d;
    }
}
