package algorithms.advancedtrees;

public final class LinkCutTree {

    private final int[] left;
    private final int[] right;
    private final int[] parent;
    private final boolean[] reversed;
    private final long[] value;
    private final long[] sum;
    private final int[] path;

    public LinkCutTree(long[] values) {
        int n = values.length + 1;
        left = new int[n];
        right = new int[n];
        parent = new int[n];
        reversed = new boolean[n];
        value = new long[n];
        sum = new long[n];
        path = new int[n];
        for (int i = 0; i < values.length; i++) {
            value[i + 1] = values[i];
            sum[i + 1] = values[i];
        }
    }

    public int size() {
        return value.length - 1;
    }

    public boolean connected(int u, int v) {
        check(u);
        check(v);
        return findRoot(u + 1) == findRoot(v + 1);
    }

    public boolean link(int u, int v) {
        if (connected(u, v)) return false;
        makeRoot(u + 1);
        parent[u + 1] = v + 1;
        return true;
    }

    public boolean cut(int u, int v) {
        check(u);
        check(v);
        int x = u + 1;
        int y = v + 1;
        makeRoot(x);
        access(y);
        push(x);
        if (left[y] != x || right[x] != 0) return false;
        left[y] = 0;
        parent[x] = 0;
        pull(y);
        return true;
    }

    public void set(int v, long x) {
        check(v);
        access(v + 1);
        value[v + 1] = x;
        pull(v + 1);
    }

    public long pathSum(int u, int v) {
        if (!connected(u, v)) throw new IllegalStateException("vertices are not connected");
        makeRoot(u + 1);
        access(v + 1);
        return sum[v + 1];
    }

    public int lca(int r, int u, int v) {
        if (!connected(r, u) || !connected(r, v)) throw new IllegalStateException("vertices are not connected");
        makeRoot(r + 1);
        access(u + 1);
        return access(v + 1) - 1;
    }

    private void check(int v) {
        if (v < 0 || v >= size()) throw new IndexOutOfBoundsException("vertex out of range");
    }

    private boolean isRoot(int x) {
        int p = parent[x];
        return p == 0 || (left[p] != x && right[p] != x);
    }

    private void pull(int x) {
        sum[x] = value[x] + sum[left[x]] + sum[right[x]];
    }

    private void push(int x) {
        if (!reversed[x]) return;
        int swap = left[x];
        left[x] = right[x];
        right[x] = swap;
        if (left[x] != 0) reversed[left[x]] ^= true;
        if (right[x] != 0) reversed[right[x]] ^= true;
        reversed[x] = false;
    }

    private void rotate(int x) {
        int p = parent[x];
        int g = parent[p];
        boolean isRight = right[p] == x;
        if (!isRoot(p)) {
            if (right[g] == p) right[g] = x;
            else left[g] = x;
        }
        parent[x] = g;
        if (isRight) {
            right[p] = left[x];
            if (left[x] != 0) parent[left[x]] = p;
            left[x] = p;
        } else {
            left[p] = right[x];
            if (right[x] != 0) parent[right[x]] = p;
            right[x] = p;
        }
        parent[p] = x;
        pull(p);
        pull(x);
    }

    private void splay(int x) {
        int length = 0;
        for (int y = x;; y = parent[y]) {
            path[length++] = y;
            if (isRoot(y)) break;
        }
        for (int i = length - 1; i >= 0; i--) push(path[i]);
        while (!isRoot(x)) {
            int p = parent[x];
            if (!isRoot(p)) {
                int g = parent[p];
                rotate((right[g] == p) == (right[p] == x) ? p : x);
            }
            rotate(x);
        }
    }

    private int access(int x) {
        int last = 0;
        for (int y = x; y != 0; y = parent[y]) {
            splay(y);
            right[y] = last;
            pull(y);
            last = y;
        }
        splay(x);
        return last;
    }

    private void makeRoot(int x) {
        access(x);
        reversed[x] ^= true;
        push(x);
    }

    private int findRoot(int x) {
        access(x);
        push(x);
        while (left[x] != 0) {
            x = left[x];
            push(x);
        }
        splay(x);
        return x;
    }
}
