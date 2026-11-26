package algorithms.trees;

import java.util.Arrays;

public final class DisjointSetUnion {

    private final int[] parent;
    private final int[] size;
    private int components;

    public DisjointSetUnion(int n) {
        parent = new int[n];
        size = new int[n];
        for (int i = 0; i < n; i++) parent[i] = i;
        Arrays.fill(size, 1);
        components = n;
    }

    public int find(int x) {
        int root = x;
        while (parent[root] != root) root = parent[root];
        while (parent[x] != root) {
            int next = parent[x];
            parent[x] = root;
            x = next;
        }
        return root;
    }

    public boolean unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) return false;
        if (size[a] < size[b]) {
            int t = a;
            a = b;
            b = t;
        }
        parent[b] = a;
        size[a] += size[b];
        components--;
        return true;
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
