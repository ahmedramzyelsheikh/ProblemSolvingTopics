package algorithms.geometry;

import java.util.Arrays;
import java.util.Comparator;
import java.util.List;

/** Closest pair of at least two points by divide and conquer, O(n log n). */
public final class ClosestPair {

    /** The squared distance and one closest pair. */
    public record Result(long distance2, Point a, Point b) {
    }

    private final Point[] points;
    private final Point[] buffer;
    private Result best;

    private ClosestPair(List<Point> input) {
        points = input.stream().sorted().toArray(Point[]::new);
        buffer = new Point[points.length];
        best = new Result(Long.MAX_VALUE, points[0], points[1]);
    }

    public static Result find(List<Point> input) {
        ClosestPair solver = new ClosestPair(input);
        solver.solve(0, solver.points.length);
        return solver.best;
    }

    private void consider(Point a, Point b) {
        long d = Vectors.norm2(b.subtract(a));
        if (d < best.distance2()) best = new Result(d, a, b);
    }

    /** Solves points[low, high) and leaves that range sorted by y. */
    private void solve(int low, int high) {
        if (high - low <= 3) {
            for (int i = low; i < high; i++) {
                for (int j = i + 1; j < high; j++) consider(points[i], points[j]);
            }
            Arrays.sort(points, low, high, Comparator.comparingLong(Point::y));
            return;
        }
        int mid = (low + high) / 2;
        long splitX = points[mid].x();
        solve(low, mid);
        solve(mid, high);
        int left = low;
        int right = mid;
        int k = 0;
        while (left < mid || right < high) {
            buffer[k++] = right >= high || (left < mid && points[left].y() <= points[right].y()) ? points[left++] : points[right++];
        }
        System.arraycopy(buffer, 0, points, low, high - low);
        int strip = 0;
        for (int i = low; i < high; i++) {
            long dx = points[i].x() - splitX;
            if (dx * dx >= best.distance2()) continue;
            for (int s = strip - 1; s >= 0; s--) {
                long dy = points[i].y() - buffer[s].y();
                if (dy * dy >= best.distance2()) break;
                consider(points[i], buffer[s]);
            }
            buffer[strip++] = points[i];
        }
    }
}
