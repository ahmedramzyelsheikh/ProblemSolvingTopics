package algorithms.graphalgorithms;

import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;
import java.util.OptionalLong;

public final class FunctionalGraph {

    private final int[] next;
    private final int[] cycle;
    private final int[] position;
    private final int[] distance;
    private final int[] entry;
    private final List<Integer> lengths = new ArrayList<>();
    private final int[] tin;
    private final int[] tout;

    public FunctionalGraph(int[] successor) {
        int n = successor.length;
        for (int x : successor) if (x < 0 || x >= n) throw new IndexOutOfBoundsException("successor out of range");
        next = successor.clone();
        cycle = new int[n];
        position = new int[n];
        distance = new int[n];
        entry = new int[n];
        Arrays.fill(cycle, -1);
        Arrays.fill(position, -1);
        Arrays.fill(entry, -1);
        int[] state = new int[n];
        for (int s = 0; s < n; s++) {
            if (state[s] != 0) continue;
            List<Integer> walk = new ArrayList<>();
            int v = s;
            while (state[v] == 0) {
                state[v] = 1;
                walk.add(v);
                v = next[v];
            }
            if (state[v] == 1) {
                int id = lengths.size();
                int length = 0;
                int x = v;
                do {
                    cycle[x] = id;
                    position[x] = length++;
                    entry[x] = x;
                    x = next[x];
                } while (x != v);
                lengths.add(length);
            }
            for (int w : walk) state[w] = 2;
        }
        List<List<Integer>> children = new ArrayList<>();
        for (int i = 0; i < n; i++) children.add(new ArrayList<>());
        for (int v = 0; v < n; v++) if (position[v] == -1) children.get(next[v]).add(v);
        tin = new int[n];
        tout = new int[n];
        int timer = 0;
        int[] stackVertex = new int[n];
        int[] stackIndex = new int[n];
        for (int root = 0; root < n; root++) {
            if (position[root] == -1) continue;
            int top = 0;
            tin[root] = timer++;
            stackVertex[top] = root;
            stackIndex[top++] = 0;
            while (top > 0) {
                int u = stackVertex[top - 1];
                if (stackIndex[top - 1] < children.get(u).size()) {
                    int c = children.get(u).get(stackIndex[top - 1]++);
                    distance[c] = distance[u] + 1;
                    entry[c] = entry[u];
                    cycle[c] = cycle[u];
                    tin[c] = timer++;
                    stackVertex[top] = c;
                    stackIndex[top++] = 0;
                } else {
                    tout[u] = timer++;
                    top--;
                }
            }
        }
    }

    public int cycleCount() {
        return lengths.size();
    }

    public int successor(int v) {
        return next[v];
    }

    public int cycleId(int v) {
        return cycle[v];
    }

    public int cycleLength(int v) {
        return lengths.get(cycle[v]);
    }

    public boolean onCycle(int v) {
        return position[v] != -1;
    }

    public int distanceToCycle(int v) {
        return distance[v];
    }

    public int cycleEntry(int v) {
        return entry[v];
    }

    public OptionalLong steps(int from, int to) {
        if (cycle[from] != cycle[to]) return OptionalLong.empty();
        if (onCycle(to)) {
            int length = cycleLength(to);
            int entryPosition = position[entry[from]];
            return OptionalLong.of(distance[from] + Math.floorMod(position[to] - entryPosition, length));
        }
        if (tin[to] <= tin[from] && tout[from] <= tout[to]) return OptionalLong.of(distance[from] - distance[to]);
        return OptionalLong.empty();
    }
}
