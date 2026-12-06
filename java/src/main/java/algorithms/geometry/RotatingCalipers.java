package algorithms.geometry;

import java.util.List;

public final class RotatingCalipers {

    /** The squared diameter and one farthest pair. */
    public record FarthestPair(long distance2, Point a, Point b) {
    }

    private RotatingCalipers() {
    }

    /** Farthest pair (diameter): squared distance and one pair. Hull + rotating calipers, O(n log n). */
    public static FarthestPair farthestPair(List<Point> points) {
        List<Point> hull = ConvexHull.build(points);
        int h = hull.size();
        if (h == 1) return new FarthestPair(0, hull.get(0), hull.get(0));
        if (h == 2) return new FarthestPair(Vectors.norm2(hull.get(1).subtract(hull.get(0))), hull.get(0), hull.get(1));
        FarthestPair best = new FarthestPair(-1, hull.get(0), hull.get(0));
        for (int i = 0, j = 1; i < h; i++) {
            int next = (i + 1) % h;
            while (Vectors.cross(hull.get(next).subtract(hull.get(i)), hull.get((j + 1) % h).subtract(hull.get(j))) > 0) j = (j + 1) % h;
            best = better(best, hull.get(i), hull.get(j));
            best = better(best, hull.get(next), hull.get(j));
        }
        return best;
    }

    private static FarthestPair better(FarthestPair best, Point a, Point b) {
        long d = Vectors.norm2(b.subtract(a));
        return d > best.distance2() ? new FarthestPair(d, a, b) : best;
    }

    /** Smallest distance between two parallel lines enclosing all points (0 for collinear input). */
    public static double width(List<Point> points) {
        List<Point> hull = ConvexHull.build(points);
        int h = hull.size();
        if (h <= 2) return 0;
        double best = Double.MAX_VALUE;
        for (int i = 0, j = 1; i < h; i++) {
            int next = (i + 1) % h;
            while (Vectors.cross(hull.get(next).subtract(hull.get(i)), hull.get((j + 1) % h).subtract(hull.get(j))) > 0) j = (j + 1) % h;
            double height = Vectors.cross(hull.get(i), hull.get(next), hull.get(j)) / Math.sqrt((double) Vectors.norm2(hull.get(next).subtract(hull.get(i))));
            best = Math.min(best, height);
        }
        return best;
    }
}
