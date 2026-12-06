package algorithms.geometry;

import java.util.List;

public final class PolygonArea {

    private PolygonArea() {
    }

    /** Shoelace formula: twice the signed area (positive for counter-clockwise order). */
    public static long twiceSignedArea(List<Point> polygon) {
        long total = 0;
        int n = polygon.size();
        for (int i = 0; i < n; i++) total += Vectors.cross(polygon.get(i), polygon.get((i + 1) % n));
        return total;
    }

    public static double area(List<Point> polygon) {
        return Math.abs(twiceSignedArea(polygon)) / 2.0;
    }

    /** Lattice points on the boundary: every edge (dx, dy) contributes gcd(|dx|, |dy|). */
    public static long boundaryLatticePoints(List<Point> polygon) {
        long total = 0;
        int n = polygon.size();
        for (int i = 0; i < n; i++) {
            Point d = polygon.get((i + 1) % n).subtract(polygon.get(i));
            total += gcd(Math.abs(d.x()), Math.abs(d.y()));
        }
        return total;
    }

    /** Pick's theorem: A = I + B/2 − 1, so I = (2A − B + 2) / 2. */
    public static long interiorLatticePoints(List<Point> polygon) {
        return (Math.abs(twiceSignedArea(polygon)) - boundaryLatticePoints(polygon) + 2) / 2;
    }

    /** Centroid {x, y} of a simple polygon with non-zero area. */
    public static double[] centroid(List<Point> polygon) {
        double cx = 0;
        double cy = 0;
        int n = polygon.size();
        for (int i = 0; i < n; i++) {
            Point p = polygon.get(i);
            Point q = polygon.get((i + 1) % n);
            double c = Vectors.cross(p, q);
            cx += (p.x() + q.x()) * c;
            cy += (p.y() + q.y()) * c;
        }
        double sixArea = 3.0 * twiceSignedArea(polygon);
        return new double[] {cx / sixArea, cy / sixArea};
    }

    private static long gcd(long a, long b) {
        return b == 0 ? a : gcd(b, a % b);
    }
}
