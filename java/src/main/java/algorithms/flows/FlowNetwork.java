package algorithms.flows;

import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;

/**
 * A directed network stored as paired residual edges: edge id and id ^ 1 are each other's reverse. Forward edges have
 * even ids and are returned by addEdge.
 */
public final class FlowNetwork {

    private final List<List<Integer>> adjacency = new ArrayList<>();
    private int[] to = new int[16];
    private long[] capacity = new long[16];
    private long[] flow = new long[16];
    private int edgeCount;

    public FlowNetwork(int n) {
        for (int i = 0; i < n; i++) adjacency.add(new ArrayList<>());
    }

    public int size() {
        return adjacency.size();
    }

    public int edgeCount() {
        return edgeCount;
    }

    public int addEdge(int from, int target, long cap) {
        if (edgeCount + 2 > to.length) {
            to = Arrays.copyOf(to, to.length * 2);
            capacity = Arrays.copyOf(capacity, capacity.length * 2);
            flow = Arrays.copyOf(flow, flow.length * 2);
        }
        int id = edgeCount;
        adjacency.get(from).add(id);
        to[id] = target;
        capacity[id] = cap;
        adjacency.get(target).add(id + 1);
        to[id + 1] = from;
        capacity[id + 1] = 0;
        edgeCount += 2;
        return id;
    }

    public List<Integer> out(int v) {
        return adjacency.get(v);
    }

    public int from(int id) {
        return to[id ^ 1];
    }

    public int to(int id) {
        return to[id];
    }

    public long flow(int id) {
        return flow[id];
    }

    public long capacity(int id) {
        return capacity[id];
    }

    public long residual(int id) {
        return capacity[id] - flow[id];
    }

    public void push(int id, long amount) {
        flow[id] += amount;
        flow[id ^ 1] -= amount;
    }

    public void resetFlow() {
        Arrays.fill(flow, 0);
    }
}
