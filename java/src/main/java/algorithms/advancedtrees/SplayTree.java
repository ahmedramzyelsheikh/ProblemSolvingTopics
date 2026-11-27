package algorithms.advancedtrees;

import java.util.Arrays;
import java.util.OptionalLong;

public final class SplayTree {

    private long[] key = new long[16];
    private int[] left = new int[16];
    private int[] right = new int[16];
    private int[] parent = new int[16];
    private int[] size = new int[16];
    private int count = 1;
    private int root;

    public int size() {
        return size[root];
    }

    public boolean contains(long k) {
        int x = find(k);
        return x != 0 && key[x] == k;
    }

    public boolean insert(long k) {
        if (root == 0) {
            root = create(k, 0);
            return true;
        }
        int x = root;
        while (true) {
            if (k == key[x]) {
                splay(x);
                return false;
            }
            int next = k < key[x] ? left[x] : right[x];
            if (next == 0) {
                int fresh = create(k, x);
                if (k < key[x]) left[x] = fresh;
                else right[x] = fresh;
                splay(fresh);
                return true;
            }
            x = next;
        }
    }

    public boolean erase(long k) {
        int x = find(k);
        if (x == 0 || key[x] != k) return false;
        int l = left[x];
        int r = right[x];
        if (l != 0) parent[l] = 0;
        if (r != 0) parent[r] = 0;
        if (l == 0) {
            root = r;
            return true;
        }
        int m = l;
        while (right[m] != 0) m = right[m];
        root = l;
        splay(m);
        right[m] = r;
        if (r != 0) parent[r] = m;
        pull(m);
        return true;
    }

    public long countLess(long k) {
        long result = 0;
        int x = root;
        int last = 0;
        while (x != 0) {
            last = x;
            if (key[x] < k) {
                result += size[left[x]] + 1;
                x = right[x];
            } else {
                x = left[x];
            }
        }
        if (last != 0) splay(last);
        return result;
    }

    public long kth(int k) {
        if (k < 0 || k >= size()) throw new IndexOutOfBoundsException("rank out of range");
        int x = root;
        while (true) {
            int leftSize = size[left[x]];
            if (k < leftSize) {
                x = left[x];
            } else if (k == leftSize) {
                splay(x);
                return key[x];
            } else {
                k -= leftSize + 1;
                x = right[x];
            }
        }
    }

    public OptionalLong lowerBound(long k) {
        int x = root;
        int last = 0;
        int best = 0;
        while (x != 0) {
            last = x;
            if (key[x] >= k) {
                best = x;
                x = left[x];
            } else {
                x = right[x];
            }
        }
        if (last != 0) splay(last);
        return best == 0 ? OptionalLong.empty() : OptionalLong.of(key[best]);
    }

    private int create(long k, int p) {
        if (count == key.length) {
            int capacity = 2 * count;
            key = Arrays.copyOf(key, capacity);
            left = Arrays.copyOf(left, capacity);
            right = Arrays.copyOf(right, capacity);
            parent = Arrays.copyOf(parent, capacity);
            size = Arrays.copyOf(size, capacity);
        }
        key[count] = k;
        parent[count] = p;
        size[count] = 1;
        return count++;
    }

    private int find(long k) {
        int x = root;
        int last = 0;
        while (x != 0) {
            last = x;
            if (k == key[x]) break;
            x = k < key[x] ? left[x] : right[x];
        }
        if (last != 0) splay(last);
        return last;
    }

    private void pull(int x) {
        size[x] = 1 + size[left[x]] + size[right[x]];
    }

    private void rotate(int x) {
        int p = parent[x];
        int g = parent[p];
        if (left[p] == x) {
            left[p] = right[x];
            if (right[x] != 0) parent[right[x]] = p;
            right[x] = p;
        } else {
            right[p] = left[x];
            if (left[x] != 0) parent[left[x]] = p;
            left[x] = p;
        }
        parent[p] = x;
        parent[x] = g;
        if (g != 0) {
            if (left[g] == p) left[g] = x;
            else right[g] = x;
        }
        pull(p);
        pull(x);
    }

    private void splay(int x) {
        while (parent[x] != 0) {
            int p = parent[x];
            int g = parent[p];
            if (g != 0) rotate((left[g] == p) == (left[p] == x) ? p : x);
            rotate(x);
        }
        root = x;
    }
}
