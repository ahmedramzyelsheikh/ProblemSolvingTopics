package algorithms.geometry;

import java.util.ArrayList;
import java.util.List;
import java.util.TreeSet;

public final class ConvexHull {

    private ConvexHull() {
    }

    public static List<Point> build(List<Point> input) {
        return build(input, false);
    }

    /**
     * Andrew's monotone chain, O(n log n): the hull counter-clockwise from the lowest-leftmost point. keepCollinear =
     * false keeps only corners; true keeps every input point on the boundary.
     */
    public static List<Point> build(List<Point> input, boolean keepCollinear) {
        List<Point> points = new ArrayList<>(new TreeSet<>(input));
        int n = points.size();
        if (n <= 2) return points;
        boolean allCollinear = true;
        for (int i = 2; i < n && allCollinear; i++) allCollinear = Vectors.cross(points.get(0), points.get(1), points.get(i)) == 0;
        if (allCollinear) return keepCollinear ? points : new ArrayList<>(List.of(points.get(0), points.get(n - 1)));
        List<Point> hull = new ArrayList<>();
        for (int i = 0; i < n; i++) {
            while (hull.size() >= 2 && bad(hull.get(hull.size() - 2), hull.get(hull.size() - 1), points.get(i), keepCollinear)) {
                hull.remove(hull.size() - 1);
            }
            hull.add(points.get(i));
        }
        int lower = hull.size();
        for (int i = n - 2; i >= 0; i--) {
            while (hull.size() > lower && bad(hull.get(hull.size() - 2), hull.get(hull.size() - 1), points.get(i), keepCollinear)) {
                hull.remove(hull.size() - 1);
            }
            hull.add(points.get(i));
        }
        hull.remove(hull.size() - 1);
        return hull;
    }

    private static boolean bad(Point a, Point b, Point c, boolean keepCollinear) {
        long turn = Vectors.cross(a, b, c);
        return keepCollinear ? turn < 0 : turn <= 0;
    }
}
