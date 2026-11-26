package algorithms.graphalgorithms;

import algorithms.graphalgorithms.Weighted.Edge;
import algorithms.trees.DisjointSetUnion;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.Comparator;
import java.util.List;
import java.util.OptionalLong;
import java.util.PriorityQueue;

public final class MinimumSpanningTree {

    public record SpanningForest(long weight, List<Integer> edges, int components) {
    }

    private MinimumSpanningTree() {
    }

    public static SpanningForest kruskal(int n, List<Edge> edges) {
        List<Integer> order = new ArrayList<>();
        for (int i = 0; i < edges.size(); i++) order.add(i);
        order.sort(Comparator.<Integer>comparingLong(id -> edges.get(id).weight()).thenComparingInt(id -> id));
        DisjointSetUnion dsu = new DisjointSetUnion(n);
        long weight = 0;
        List<Integer> chosen = new ArrayList<>();
        for (int id : order) {
            Edge e = edges.get(id);
            if (!dsu.unite(e.from(), e.to())) continue;
            weight += e.weight();
            chosen.add(id);
        }
        return new SpanningForest(weight, chosen, dsu.components());
    }

    public static SpanningForest prim(int n, List<Edge> edges) {
        List<List<int[]>> incident = new ArrayList<>();
        for (int i = 0; i < n; i++) incident.add(new ArrayList<>());
        for (int id = 0; id < edges.size(); id++) {
            incident.get(edges.get(id).from()).add(new int[] {edges.get(id).to(), id});
            incident.get(edges.get(id).to()).add(new int[] {edges.get(id).from(), id});
        }
        boolean[] inTree = new boolean[n];
        long weight = 0;
        List<Integer> chosen = new ArrayList<>();
        int components = 0;
        PriorityQueue<long[]> heap = new PriorityQueue<>(Comparator.<long[]>comparingLong(a -> a[0]).thenComparingLong(a -> a[1]));
        for (int root = 0; root < n; root++) {
            if (inTree[root]) continue;
            components++;
            heap.add(new long[] {0, -1, root});
            while (!heap.isEmpty()) {
                long[] item = heap.poll();
                int v = (int) item[2];
                if (inTree[v]) continue;
                inTree[v] = true;
                if (item[1] >= 0) {
                    weight += item[0];
                    chosen.add((int) item[1]);
                }
                for (int[] arc : incident.get(v))
                    if (!inTree[arc[0]]) heap.add(new long[] {edges.get(arc[1]).weight(), arc[1], arc[0]});
            }
        }
        return new SpanningForest(weight, chosen, components);
    }

    public static OptionalLong primDense(long[][] weight) {
        int n = weight.length;
        if (n == 0) return OptionalLong.of(0);
        long[] best = new long[n];
        Arrays.fill(best, Weighted.UNREACHABLE);
        boolean[] inTree = new boolean[n];
        best[0] = 0;
        long total = 0;
        for (int round = 0; round < n; round++) {
            int u = -1;
            for (int v = 0; v < n; v++) if (!inTree[v] && (u == -1 || best[v] < best[u])) u = v;
            if (best[u] == Weighted.UNREACHABLE) return OptionalLong.empty();
            inTree[u] = true;
            total += best[u];
            for (int v = 0; v < n; v++) if (!inTree[v] && weight[u][v] < best[v]) best[v] = weight[u][v];
        }
        return OptionalLong.of(total);
    }

    public static SpanningForest boruvka(int n, List<Edge> edges) {
        DisjointSetUnion dsu = new DisjointSetUnion(n);
        long weight = 0;
        List<Integer> chosen = new ArrayList<>();
        while (true) {
            int[] cheapest = new int[n];
            Arrays.fill(cheapest, -1);
            for (int id = 0; id < edges.size(); id++) {
                int a = dsu.find(edges.get(id).from());
                int b = dsu.find(edges.get(id).to());
                if (a == b) continue;
                if (better(edges, id, cheapest[a])) cheapest[a] = id;
                if (better(edges, id, cheapest[b])) cheapest[b] = id;
            }
            boolean merged = false;
            for (int id : cheapest) {
                if (id < 0 || !dsu.unite(edges.get(id).from(), edges.get(id).to())) continue;
                weight += edges.get(id).weight();
                chosen.add(id);
                merged = true;
            }
            if (!merged) break;
        }
        return new SpanningForest(weight, chosen, dsu.components());
    }

    private static boolean better(List<Edge> edges, int a, int b) {
        if (b < 0) return true;
        long wa = edges.get(a).weight();
        long wb = edges.get(b).weight();
        return wa < wb || (wa == wb && a < b);
    }
}
