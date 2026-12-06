package algorithms.geometry;

public final class Segments {

    private Segments() {
    }

    /** Is p on the closed segment ab? */
    public static boolean onSegment(Point p, Point a, Point b) {
        return Vectors.cross(a, b, p) == 0 && Math.min(a.x(), b.x()) <= p.x() && p.x() <= Math.max(a.x(), b.x())
                && Math.min(a.y(), b.y()) <= p.y() && p.y() <= Math.max(a.y(), b.y());
    }

    /** Do the closed segments ab and cd share at least one point? Exact for integers. */
    public static boolean intersect(Point a, Point b, Point c, Point d) {
        int o1 = Vectors.orientation(a, b, c);
        int o2 = Vectors.orientation(a, b, d);
        int o3 = Vectors.orientation(c, d, a);
        int o4 = Vectors.orientation(c, d, b);
        if (o1 * o2 < 0 && o3 * o4 < 0) return true;
        return onSegment(c, a, b) || onSegment(d, a, b) || onSegment(a, c, d) || onSegment(b, c, d);
    }

    /** The single intersection point {x, y} of non-parallel segments ab and cd, or null. */
    public static double[] intersectionPoint(Point a, Point b, Point c, Point d) {
        long denominator = Vectors.cross(b.subtract(a), d.subtract(c));
        if (denominator == 0 || !intersect(a, b, c, d)) return null;
        double t = (double) Vectors.cross(c.subtract(a), d.subtract(c)) / denominator;
        return new double[] {a.x() + t * (b.x() - a.x()), a.y() + t * (b.y() - a.y())};
    }

    /** The common part {from, to} of two collinear segments, or null. */
    public static Point[] collinearOverlap(Point a, Point b, Point c, Point d) {
        if (Vectors.cross(a, b, c) != 0 || Vectors.cross(a, b, d) != 0 || Vectors.cross(c, d, a) != 0 || Vectors.cross(c, d, b) != 0) return null;
        if (b.compareTo(a) < 0) {
            Point swap = a;
            a = b;
            b = swap;
        }
        if (d.compareTo(c) < 0) {
            Point swap = c;
            c = d;
            d = swap;
        }
        Point from = a.compareTo(c) > 0 ? a : c;
        Point to = b.compareTo(d) < 0 ? b : d;
        return to.compareTo(from) < 0 ? null : new Point[] {from, to};
    }

    /** Distance from p to the closed segment ab. */
    public static double distanceToSegment(Point p, Point a, Point b) {
        if (a.equals(b) || Vectors.dot(p.subtract(a), b.subtract(a)) <= 0) return Math.sqrt((double) Vectors.norm2(p.subtract(a)));
        if (Vectors.dot(p.subtract(b), a.subtract(b)) <= 0) return Math.sqrt((double) Vectors.norm2(p.subtract(b)));
        return Vectors.distanceToLine(p, a, b);
    }

    /** Distance between the closed segments ab and cd. */
    public static double distance(Point a, Point b, Point c, Point d) {
        if (intersect(a, b, c, d)) return 0;
        return Math.min(Math.min(distanceToSegment(a, c, d), distanceToSegment(b, c, d)),
                Math.min(distanceToSegment(c, a, b), distanceToSegment(d, a, b)));
    }
}
