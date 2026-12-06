package algorithms.geometry;

import algorithms.geometry.HalfPlaneIntersection.PointD;
import java.util.ArrayList;
import java.util.Collections;
import java.util.List;
import java.util.Random;

public final class Circles {

    /** A circle with centre c and radius r. */
    public record Circle(PointD c, double r) {
        public boolean contains(PointD p, double eps) {
            return Math.hypot(p.x() - c.x(), p.y() - c.y()) <= r + eps;
        }

        public boolean contains(PointD p) {
            return contains(p, 1e-7);
        }
    }

    private static final double EPS = 1e-9;

    private Circles() {
    }

    private static double dot(PointD a, PointD b) {
        return a.x() * b.x() + a.y() * b.y();
    }

    /** Intersection of a circle with the line through a and b: 0, 1 (tangent) or 2 points. */
    public static List<PointD> lineIntersection(Circle circle, PointD a, PointD b) {
        PointD d = b.subtract(a);
        PointD foot = a.add(d.multiply(dot(circle.c().subtract(a), d) / dot(d, d)));
        double h2 = circle.r() * circle.r() - dot(circle.c().subtract(foot), circle.c().subtract(foot));
        List<PointD> result = new ArrayList<>();
        if (h2 < -EPS) return result;
        if (h2 <= EPS) {
            result.add(foot);
            return result;
        }
        PointD offset = d.multiply(Math.sqrt(h2) / Math.sqrt(dot(d, d)));
        result.add(foot.subtract(offset));
        result.add(foot.add(offset));
        return result;
    }

    /** Intersection of two circles: 0, 1 (tangent) or 2 points; empty for identical circles. */
    public static List<PointD> circleIntersection(Circle a, Circle b) {
        List<PointD> result = new ArrayList<>();
        PointD d = b.c().subtract(a.c());
        double dist2 = dot(d, d);
        if (dist2 < EPS) return result;
        double dist = Math.sqrt(dist2);
        if (dist > a.r() + b.r() + EPS || dist < Math.abs(a.r() - b.r()) - EPS) return result;
        double x = (dist2 + a.r() * a.r() - b.r() * b.r()) / (2 * dist);
        double h2 = a.r() * a.r() - x * x;
        PointD center = a.c().add(d.multiply(x / dist));
        if (h2 <= EPS) {
            result.add(center);
            return result;
        }
        PointD offset = new PointD(-d.y(), d.x()).multiply(Math.sqrt(h2) / dist);
        result.add(center.add(offset));
        result.add(center.subtract(offset));
        return result;
    }

    /** The circle through three non-collinear points, or null. */
    public static Circle circumcircle(PointD a, PointD b, PointD c) {
        PointD ab = b.subtract(a);
        PointD ac = c.subtract(a);
        double denominator = 2 * HalfPlaneIntersection.cross(ab, ac);
        if (Math.abs(denominator) < 1e-12) return null;
        double ab2 = dot(ab, ab);
        double ac2 = dot(ac, ac);
        PointD center = a.add(new PointD((ac.y() * ab2 - ab.y() * ac2) / denominator, (ab.x() * ac2 - ac.x() * ab2) / denominator));
        return new Circle(center, Math.hypot(center.x() - a.x(), center.y() - a.y()));
    }

    /** Smallest circle containing every point: Welzl's algorithm, expected O(n) after shuffling. */
    public static Circle minimumEnclosingCircle(List<PointD> input) {
        List<PointD> points = new ArrayList<>(input);
        Collections.shuffle(points, new Random(12345));
        Circle circle = new Circle(points.isEmpty() ? new PointD(0, 0) : points.get(0), 0);
        for (int i = 1; i < points.size(); i++) {
            if (circle.contains(points.get(i))) continue;
            circle = new Circle(points.get(i), 0);
            for (int j = 0; j < i; j++) {
                if (circle.contains(points.get(j))) continue;
                circle = fromTwo(points.get(i), points.get(j));
                for (int k = 0; k < j; k++) {
                    if (circle.contains(points.get(k))) continue;
                    Circle through = circumcircle(points.get(i), points.get(j), points.get(k));
                    if (through != null) circle = through;
                }
            }
        }
        return circle;
    }

    private static Circle fromTwo(PointD a, PointD b) {
        PointD center = new PointD((a.x() + b.x()) / 2, (a.y() + b.y()) / 2);
        return new Circle(center, Math.hypot(a.x() - center.x(), a.y() - center.y()));
    }
}
