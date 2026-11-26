package algorithms.trees;

import java.util.ArrayList;
import java.util.List;

public final class BinaryTrie {

    private final int bits;
    private final List<int[]> child = new ArrayList<>();
    private final List<Integer> count = new ArrayList<>();

    public BinaryTrie(int bits) {
        if (bits < 1 || bits > 62) throw new IllegalArgumentException("bits must be in [1, 62]");
        this.bits = bits;
        addNode();
    }

    public BinaryTrie() {
        this(30);
    }

    public int size() {
        return count.get(0);
    }

    public void insert(long x) {
        check(x);
        int u = 0;
        increment(u, 1);
        for (int bit = bits - 1; bit >= 0; bit--) {
            int b = (int) (x >>> bit & 1);
            if (child.get(u)[b] < 0) {
                child.get(u)[b] = child.size();
                addNode();
            }
            u = child.get(u)[b];
            increment(u, 1);
        }
    }

    public boolean contains(long x) {
        check(x);
        int u = 0;
        for (int bit = bits - 1; bit >= 0; bit--) {
            int next = child.get(u)[(int) (x >>> bit & 1)];
            if (next < 0 || count.get(next) == 0) return false;
            u = next;
        }
        return true;
    }

    public boolean remove(long x) {
        if (!contains(x)) return false;
        int u = 0;
        increment(u, -1);
        for (int bit = bits - 1; bit >= 0; bit--) {
            u = child.get(u)[(int) (x >>> bit & 1)];
            increment(u, -1);
        }
        return true;
    }

    public long maxXor(long x) {
        return extremeXor(x, true);
    }

    public long minXor(long x) {
        return extremeXor(x, false);
    }

    public int countXorLess(long x, long limit) {
        check(x);
        if (limit >>> bits != 0) return size();
        int total = 0;
        int u = 0;
        for (int bit = bits - 1; bit >= 0 && u >= 0; bit--) {
            int xb = (int) (x >>> bit & 1);
            if ((limit >>> bit & 1) == 1) {
                if (child.get(u)[xb] >= 0) total += count.get(child.get(u)[xb]);
                u = child.get(u)[xb ^ 1];
            } else {
                u = child.get(u)[xb];
            }
        }
        return total;
    }

    private void addNode() {
        child.add(new int[] {-1, -1});
        count.add(0);
    }

    private void increment(int u, int delta) {
        count.set(u, count.get(u) + delta);
    }

    private void check(long x) {
        if (x < 0 || x >>> bits != 0) throw new IllegalArgumentException("value has more bits than the trie");
    }

    private long extremeXor(long x, boolean maximise) {
        check(x);
        if (size() == 0) throw new IllegalStateException("the trie is empty");
        long result = 0;
        int u = 0;
        for (int bit = bits - 1; bit >= 0; bit--) {
            int wanted = (int) (x >>> bit & 1) ^ (maximise ? 1 : 0);
            int preferred = child.get(u)[wanted];
            if (preferred >= 0 && count.get(preferred) > 0) {
                if (maximise) result |= 1L << bit;
                u = preferred;
            } else {
                if (!maximise) result |= 1L << bit;
                u = child.get(u)[wanted ^ 1];
            }
        }
        return result;
    }
}
