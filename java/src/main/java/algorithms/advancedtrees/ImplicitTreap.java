package algorithms.advancedtrees;

import java.util.ArrayDeque;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.Deque;
import java.util.List;
import java.util.Random;

public final class ImplicitTreap {

    private final Random random;
    private int[] left = new int[16];
    private int[] right = new int[16];
    private int[] priority = new int[16];
    private int[] size = new int[16];
    private long[] value = new long[16];
    private long[] sum = new long[16];
    private long[] lazy = new long[16];
    private boolean[] reversed = new boolean[16];
    private int count = 1;
    private int root;

    public ImplicitTreap() {
        this(5489);
    }

    public ImplicitTreap(long seed) {
        random = new Random(seed);
    }

    public int size() {
        return size[root];
    }

    public void insert(int position, long x) {
        if (position < 0 || position > size()) throw new IndexOutOfBoundsException("position out of range");
        if (count == left.length) grow();
        int fresh = count++;
        priority[fresh] = random.nextInt();
        size[fresh] = 1;
        value[fresh] = x;
        sum[fresh] = x;
        int[] parts = split(root, position);
        root = merge(merge(parts[0], fresh), parts[1]);
    }

    public void erase(int position) {
        check(position, position + 1);
        int[] first = split(root, position);
        int[] second = split(first[1], 1);
        root = merge(first[0], second[1]);
    }

    public long get(int position) {
        return sum(position, position + 1);
    }

    public void reverse(int l, int r) {
        check(l, r);
        int[] first = split(root, l);
        int[] second = split(first[1], r - l);
        reversed[second[0]] ^= true;
        root = merge(merge(first[0], second[0]), second[1]);
    }

    public void add(int l, int r, long delta) {
        check(l, r);
        int[] first = split(root, l);
        int[] second = split(first[1], r - l);
        addTo(second[0], delta);
        root = merge(merge(first[0], second[0]), second[1]);
    }

    public long sum(int l, int r) {
        check(l, r);
        int[] first = split(root, l);
        int[] second = split(first[1], r - l);
        long result = sum[second[0]];
        root = merge(merge(first[0], second[0]), second[1]);
        return result;
    }

    public List<Long> toList() {
        List<Long> out = new ArrayList<>(size());
        Deque<Integer> stack = new ArrayDeque<>();
        int t = root;
        while (t != 0 || !stack.isEmpty()) {
            while (t != 0) {
                push(t);
                stack.push(t);
                t = left[t];
            }
            t = stack.pop();
            out.add(value[t]);
            t = right[t];
        }
        return out;
    }

    private void check(int l, int r) {
        if (l < 0 || r > size() || l >= r) throw new IndexOutOfBoundsException("empty or invalid range");
    }

    private void grow() {
        int capacity = 2 * left.length;
        left = Arrays.copyOf(left, capacity);
        right = Arrays.copyOf(right, capacity);
        priority = Arrays.copyOf(priority, capacity);
        size = Arrays.copyOf(size, capacity);
        value = Arrays.copyOf(value, capacity);
        sum = Arrays.copyOf(sum, capacity);
        lazy = Arrays.copyOf(lazy, capacity);
        reversed = Arrays.copyOf(reversed, capacity);
    }

    private void addTo(int t, long delta) {
        if (t == 0) return;
        value[t] += delta;
        sum[t] += delta * size[t];
        lazy[t] += delta;
    }

    private void push(int t) {
        if (reversed[t]) {
            int swap = left[t];
            left[t] = right[t];
            right[t] = swap;
            if (left[t] != 0) reversed[left[t]] ^= true;
            if (right[t] != 0) reversed[right[t]] ^= true;
            reversed[t] = false;
        }
        if (lazy[t] != 0) {
            addTo(left[t], lazy[t]);
            addTo(right[t], lazy[t]);
            lazy[t] = 0;
        }
    }

    private void pull(int t) {
        size[t] = 1 + size[left[t]] + size[right[t]];
        sum[t] = value[t] + sum[left[t]] + sum[right[t]];
    }

    private int[] split(int t, int k) {
        if (t == 0) return new int[] {0, 0};
        push(t);
        if (size[left[t]] >= k) {
            int[] parts = split(left[t], k);
            left[t] = parts[1];
            pull(t);
            return new int[] {parts[0], t};
        }
        int[] parts = split(right[t], k - size[left[t]] - 1);
        right[t] = parts[0];
        pull(t);
        return new int[] {t, parts[1]};
    }

    private int merge(int a, int b) {
        if (a == 0) return b;
        if (b == 0) return a;
        if (priority[a] > priority[b]) {
            push(a);
            right[a] = merge(right[a], b);
            pull(a);
            return a;
        }
        push(b);
        left[b] = merge(a, left[b]);
        pull(b);
        return b;
    }
}
