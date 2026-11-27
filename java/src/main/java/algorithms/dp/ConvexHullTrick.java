package algorithms.dp;

import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;

public final class ConvexHullTrick {

    public record Line(long slope, long intercept) {
        public long at(long x) {
            return slope * x + intercept;
        }
    }

    public static final class LiChaoTree {
        private final long low;
        private final long high;
        private final List<Line> line = new ArrayList<>();
        private final List<Integer> left = new ArrayList<>();
        private final List<Integer> right = new ArrayList<>();

        public LiChaoTree(long low, long high) {
            if (low > high) throw new IllegalArgumentException("empty range");
            this.low = low;
            this.high = high;
            create();
        }

        public void addLine(long slope, long intercept) {
            Line current = new Line(slope, intercept);
            int node = 0;
            long lo = low;
            long hi = high;
            while (true) {
                Line here = line.get(node);
                if (here == null) {
                    line.set(node, current);
                    return;
                }
                long mid = lo + (hi - lo) / 2;
                boolean betterLeft = current.at(lo) < here.at(lo);
                boolean betterMid = current.at(mid) < here.at(mid);
                if (betterMid) {
                    line.set(node, current);
                    current = here;
                }
                if (lo == hi) return;
                if (betterLeft != betterMid) {
                    if (left.get(node) < 0) left.set(node, create());
                    node = left.get(node);
                    hi = mid;
                } else {
                    if (right.get(node) < 0) right.set(node, create());
                    node = right.get(node);
                    lo = mid + 1;
                }
            }
        }

        public long query(long x) {
            if (x < low || x > high) throw new IndexOutOfBoundsException("x outside the range");
            long best = Long.MAX_VALUE;
            int node = 0;
            long lo = low;
            long hi = high;
            while (node >= 0) {
                Line here = line.get(node);
                if (here != null) best = Math.min(best, here.at(x));
                long mid = lo + (hi - lo) / 2;
                if (x <= mid) {
                    node = left.get(node);
                    hi = mid;
                } else {
                    node = right.get(node);
                    lo = mid + 1;
                }
            }
            return best;
        }

        private int create() {
            line.add(null);
            left.add(-1);
            right.add(-1);
            return line.size() - 1;
        }
    }

    public static final class MonotoneCht {
        private final List<Line> lines = new ArrayList<>();
        private int pointer;
        private long lastQuery = Long.MIN_VALUE;

        public void addLine(long slope, long intercept) {
            if (!lines.isEmpty() && slope > lines.get(lines.size() - 1).slope()) throw new IllegalArgumentException("slopes must be non-increasing");
            Line current = new Line(slope, intercept);
            if (!lines.isEmpty() && lines.get(lines.size() - 1).slope() == slope) {
                if (lines.get(lines.size() - 1).intercept() <= intercept) return;
                lines.remove(lines.size() - 1);
            }
            while (lines.size() >= 2 && useless(lines.get(lines.size() - 2), lines.get(lines.size() - 1), current)) lines.remove(lines.size() - 1);
            lines.add(current);
            if (pointer >= lines.size()) pointer = lines.size() - 1;
        }

        public long query(long x) {
            if (lines.isEmpty()) throw new IllegalStateException("no lines");
            if (x < lastQuery) throw new IllegalArgumentException("queries must be non-decreasing");
            lastQuery = x;
            while (pointer + 1 < lines.size() && lines.get(pointer + 1).at(x) <= lines.get(pointer).at(x)) pointer++;
            return lines.get(pointer).at(x);
        }

        private static boolean useless(Line a, Line b, Line c) {
            return compareProducts(c.intercept() - a.intercept(), a.slope() - b.slope(), b.intercept() - a.intercept(), a.slope() - c.slope()) <= 0;
        }

        private static int compareProducts(long a, long b, long c, long d) {
            long highLeft = Math.multiplyHigh(a, b);
            long highRight = Math.multiplyHigh(c, d);
            if (highLeft != highRight) return Long.compare(highLeft, highRight);
            return Long.compareUnsigned(a * b, c * d);
        }
    }

    private ConvexHullTrick() {
    }

    public static long frogMinCost(long[] heights, long jumpCost) {
        if (heights.length == 0) throw new IllegalArgumentException("no stones");
        LiChaoTree tree = new LiChaoTree(Arrays.stream(heights).min().orElseThrow(), Arrays.stream(heights).max().orElseThrow());
        long best = 0;
        tree.addLine(-2 * heights[0], heights[0] * heights[0]);
        for (int j = 1; j < heights.length; j++) {
            best = heights[j] * heights[j] + jumpCost + tree.query(heights[j]);
            tree.addLine(-2 * heights[j], best + heights[j] * heights[j]);
        }
        return best;
    }
}
