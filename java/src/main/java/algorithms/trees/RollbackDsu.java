package algorithms.trees;

import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;

public final class RollbackDsu {

    private final int[] parent;
    private final int[] size;
    private final List<Integer> history = new ArrayList<>();
    private int components;

    public RollbackDsu(int n) {
        parent = new int[n];
        size = new int[n];
        for (int i = 0; i < n; i++) parent[i] = i;
        Arrays.fill(size, 1);
        components = n;
    }

    public int find(int x) {
        while (parent[x] != x) x = parent[x];
        return x;
    }

    public boolean unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) {
            history.add(-1);
            return false;
        }
        if (size[a] < size[b]) {
            int t = a;
            a = b;
            b = t;
        }
        parent[b] = a;
        size[a] += size[b];
        components--;
        history.add(b);
        return true;
    }

    public int snapshot() {
        return history.size();
    }

    public void rollback(int snapshot) {
        while (history.size() > snapshot) {
            int b = history.remove(history.size() - 1);
            if (b < 0) continue;
            int a = parent[b];
            size[a] -= size[b];
            parent[b] = b;
            components++;
        }
    }

    public boolean same(int a, int b) {
        return find(a) == find(b);
    }

    public int size(int x) {
        return size[find(x)];
    }

    public int components() {
        return components;
    }
}
