package algorithms.graphs;

import java.util.ArrayDeque;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.Collections;
import java.util.List;

public final class BreadthFirstSearch {

    public record Result(int[] distance, int[] parent, int[] origin) {
    }

    private BreadthFirstSearch() {
    }

    public static Result run(List<List<Integer>> graph, int source) {
        return multiSource(graph, new int[] {source});
    }

    public static Result multiSource(List<List<Integer>> graph, int[] sources) {
        int n = graph.size();
        int[] distance = new int[n];
        int[] parent = new int[n];
        int[] origin = new int[n];
        Arrays.fill(distance, -1);
        Arrays.fill(parent, -1);
        Arrays.fill(origin, -1);
        ArrayDeque<Integer> pending = new ArrayDeque<>();
        for (int s : sources) {
            GraphBuilder.checkVertex(n, s);
            if (distance[s] == 0) continue;
            distance[s] = 0;
            origin[s] = s;
            pending.add(s);
        }
        while (!pending.isEmpty()) {
            int u = pending.poll();
            for (int v : graph.get(u)) {
                if (distance[v] != -1) continue;
                distance[v] = distance[u] + 1;
                parent[v] = u;
                origin[v] = origin[u];
                pending.add(v);
            }
        }
        return new Result(distance, parent, origin);
    }

    public static List<Integer> reconstructPath(Result result, int target) {
        List<Integer> path = new ArrayList<>();
        if (result.distance()[target] == -1) return path;
        for (int v = target; v != -1; v = result.parent()[v]) path.add(v);
        Collections.reverse(path);
        return path;
    }
}
