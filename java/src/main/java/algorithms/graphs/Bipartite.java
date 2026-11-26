package algorithms.graphs;

import java.util.ArrayDeque;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.Collections;
import java.util.List;

public final class Bipartite {

    public record Result(boolean bipartite, int[] colour, List<Integer> oddCycle) {
    }

    private Bipartite() {
    }

    public static Result check(List<List<Integer>> undirected) {
        int n = undirected.size();
        int[] colour = new int[n];
        int[] parent = new int[n];
        Arrays.fill(colour, -1);
        Arrays.fill(parent, -1);
        for (int s = 0; s < n; s++) {
            if (colour[s] != -1) continue;
            colour[s] = 0;
            ArrayDeque<Integer> pending = new ArrayDeque<>();
            pending.add(s);
            while (!pending.isEmpty()) {
                int u = pending.poll();
                for (int v : undirected.get(u)) {
                    if (colour[v] == -1) {
                        colour[v] = 1 - colour[u];
                        parent[v] = u;
                        pending.add(v);
                        continue;
                    }
                    if (colour[v] != colour[u]) continue;
                    List<Integer> left = new ArrayList<>(List.of(u));
                    List<Integer> right = new ArrayList<>(List.of(v));
                    int a = u;
                    int b = v;
                    while (a != b) {
                        a = parent[a];
                        b = parent[b];
                        left.add(a);
                        right.add(b);
                    }
                    right.remove(right.size() - 1);
                    Collections.reverse(right);
                    left.addAll(right);
                    Collections.reverse(left);
                    return new Result(false, colour, left);
                }
            }
        }
        return new Result(true, colour, List.of());
    }
}
