package algorithms.dp;

import java.util.Collections;
import java.util.PriorityQueue;

public final class SlopeTrick {

    private static final long INFINITY = Long.MAX_VALUE / 4;
    private PriorityQueue<Long> left = new PriorityQueue<>(Collections.reverseOrder());
    private PriorityQueue<Long> right = new PriorityQueue<>();
    private long addLeft;
    private long addRight;
    private long minValue;

    public long minValue() {
        return minValue;
    }

    public void addConstant(long c) {
        minValue += c;
    }

    public void addXMinusA(long a) {
        minValue += Math.max(0, topLeft() - a);
        pushLeft(a);
        pushRight(popLeft());
    }

    public void addAMinusX(long a) {
        minValue += Math.max(0, a - topRight());
        pushRight(a);
        pushLeft(popRight());
    }

    public void addAbs(long a) {
        addXMinusA(a);
        addAMinusX(a);
    }

    public void clearRight() {
        right = new PriorityQueue<>();
    }

    public void clearLeft() {
        left = new PriorityQueue<>(Collections.reverseOrder());
    }

    public void shift(long a) {
        addLeft += a;
        addRight += a;
    }

    public long evaluate(long x) {
        long value = minValue;
        for (long stored : left) value += Math.max(0, stored + addLeft - x);
        for (long stored : right) value += Math.max(0, x - (stored + addRight));
        return value;
    }

    public static long minCostNonDecreasing(long[] a) {
        SlopeTrick f = new SlopeTrick();
        for (long x : a) {
            f.addAbs(x);
            f.clearRight();
        }
        return f.minValue();
    }

    public static long minCostStrictlyIncreasing(long[] a) {
        long[] shifted = new long[a.length];
        for (int i = 0; i < a.length; i++) shifted[i] = a[i] - i;
        return minCostNonDecreasing(shifted);
    }

    private long topLeft() {
        return left.isEmpty() ? -INFINITY : left.peek() + addLeft;
    }

    private long topRight() {
        return right.isEmpty() ? INFINITY : right.peek() + addRight;
    }

    private void pushLeft(long a) {
        left.add(a - addLeft);
    }

    private void pushRight(long a) {
        right.add(a - addRight);
    }

    private long popLeft() {
        long value = topLeft();
        if (!left.isEmpty()) left.poll();
        return value;
    }

    private long popRight() {
        long value = topRight();
        if (!right.isEmpty()) right.poll();
        return value;
    }
}
