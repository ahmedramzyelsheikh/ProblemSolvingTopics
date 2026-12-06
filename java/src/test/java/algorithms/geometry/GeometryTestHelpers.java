package algorithms.geometry;

import java.util.ArrayList;
import java.util.List;
import java.util.Random;

final class GeometryTestHelpers {

    private GeometryTestHelpers() {
    }

    /** A random simple polygon, star-shaped around the origin (strictly increasing angles, gaps below π). */
    static List<Point> randomStarPolygon(Random random, int range, int count) {
        while (true) {
            List<Point> points = new ArrayList<>();
            for (int i = 0; i < count; i++) {
                Point p = new Point(random.nextInt(2 * range + 1) - range, random.nextInt(2 * range + 1) - range);
                if (p.x() != 0 || p.y() != 0) points.add(p);
            }
            Vectors.sortByArgument(points);
            List<Point> polygon = new ArrayList<>();
            for (Point p : points) {
                if (!polygon.isEmpty()) {
                    Point last = polygon.get(polygon.size() - 1);
                    if (Vectors.cross(last, p) == 0 && Vectors.dot(last, p) > 0) continue;
                }
                polygon.add(p);
            }
            boolean ok = polygon.size() >= 3;
            for (int i = 0; ok && i < polygon.size(); i++) ok = Vectors.cross(polygon.get(i), polygon.get((i + 1) % polygon.size())) > 0;
            if (ok) return polygon;
        }
    }

    /** −1 outside, 0 boundary, 1 inside: crossing number with exact boundary detection. */
    static int locate(List<Point> polygon, Point p) {
        boolean inside = false;
        int n = polygon.size();
        for (int i = 0; i < n; i++) {
            Point a = polygon.get(i);
            Point b = polygon.get((i + 1) % n);
            if (Segments.onSegment(p, a, b)) return 0;
            if ((a.y() > p.y()) == (b.y() > p.y())) continue;
            if ((Vectors.cross(a, b, p) > 0) == (b.y() > a.y())) inside = !inside;
        }
        return inside ? 1 : -1;
    }
}
